#pragma once

#include "DSPCommon.h"
#include "WavetableBank.h"
#include "SampleLibrary.h"
#include "AbyssalOscillator.h"
#include "AbyssalFilter.h"
#include "ModulationEngine.h"
#include <array>
#include <cmath>

namespace abyssal {

struct VoicePatch {
    SynthMode synthMode = SynthMode::AncientAnalog;
    std::array<OscParams, 3> osc{};
    FilterParams filter{};
    ADSRParams ampEnv{};
    ADSRParams filterEnv{};
    ADSRParams pitchEnv{};
    float pitchEnvAmountSemi = 0.0f;
    float glideTimeSec = 0.0f;
    float velocitySens = 0.65f;
    float droneLayer = 0.0f;
    float instability = 0.10f;
    std::array<ModSlot, ModulationMatrix::kNumSlots> modMatrix{};
};

class AbyssalVoice {
public:
    void prepare(double sr, uint32_t voiceId) noexcept {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        for (int i = 0; i < 3; ++i) {
            osc[static_cast<size_t>(i)].prepare(sampleRate, 0xA8150001u + voiceId * 31u + static_cast<uint32_t>(i) * 7u);
        }
        filter.prepare(sampleRate);
        ampEnv.prepare(sampleRate);
        filterEnv.prepare(sampleRate);
        pitchEnv.prepare(sampleRate);
        driftRng.seed(0xD81F7001u + voiceId * 97u);
        reset();
    }

    void reset() noexcept {
        active = false;
        sustained = false;
        midiNote = 60;
        currentPitch = 60.0f;
        targetPitch = 60.0f;
        velocity = 1.0f;
        age = 0;
        driftVal = 0.0f;
        driftTarget = 0.0f;
        dronePhase1 = dronePhase2 = 0.0f;
        releaseClickAmp = 0.0f;
        ampEnv.reset();
        filterEnv.reset();
        pitchEnv.reset();
        filter.reset();
    }

    void startNote(int note, float vel, bool legatoRetrigger, float startFromPitch,
                   const VoicePatch* patch = nullptr, uint32_t rrCounter = 0) noexcept {
        midiNote = note;
        targetPitch = static_cast<float>(note);
        velocity = clampf(vel, 0.01f, 1.0f);
        if (!legatoRetrigger || !active) {
            currentPitch = (startFromPitch >= 0.0f) ? startFromPitch : targetPitch;
            for (int i = 0; i < 3; ++i) {
                if (patch != nullptr) {
                    osc[static_cast<size_t>(i)].triggerNote(patch->osc[static_cast<size_t>(i)], targetPitch, velocity, rrCounter + static_cast<uint32_t>(i));
                } else {
                    osc[static_cast<size_t>(i)].reset(0.0f);
                }
            }
            filter.reset();
            ampEnv.noteOn();
            filterEnv.noteOn();
            pitchEnv.noteOn();
        }
        active = true;
        sustained = false;
        age = 0;
        releaseClickAmp = 0.0f;
    }

    void stopNote(bool sustainPedalDown, SynthMode mode = SynthMode::AncientAnalog) noexcept {
        if (!active) return;
        if (sustainPedalDown) {
            sustained = true;
        } else {
            sustained = false;
            ampEnv.noteOff();
            filterEnv.noteOff();
            pitchEnv.noteOff();
            // Subtle mechanical key-release damper thump for OldKeyboard / MedievalTexture
            if (mode == SynthMode::OldKeyboard || mode == SynthMode::MedievalTexture) {
                releaseClickAmp = 0.035f * velocity;
            }
        }
    }

    void releaseSustain(SynthMode mode = SynthMode::AncientAnalog) noexcept {
        if (active && sustained) {
            sustained = false;
            ampEnv.noteOff();
            filterEnv.noteOff();
            pitchEnv.noteOff();
            if (mode == SynthMode::OldKeyboard || mode == SynthMode::MedievalTexture) {
                releaseClickAmp = 0.035f * velocity;
            }
        }
    }

    bool isActive() const noexcept { return active && ampEnv.isActive(); }
    int getNote() const noexcept { return midiNote; }
    uint64_t getAge() const noexcept { return age; }
    float getCurrentPitch() const noexcept { return currentPitch; }

    void process(const VoicePatch& patch,
                 const WavetableBank& wtBank,
                 const SampleLibrary& sampleLib,
                 float lfo1, float lfo2,
                 float randomSH, float slowDrift,
                 float pitchBendSemi, float modWheel,
                 float& outL, float& outR,
                 ModRoutingResult& globalModAccum) noexcept {
        if (!active) {
            outL = outR = 0.0f;
            return;
        }

        float ampVal = ampEnv.process(patch.ampEnv);
        if (!ampEnv.isActive()) {
            active = false;
            outL = outR = 0.0f;
            return;
        }

        ++age;
        float fltVal = filterEnv.process(patch.filterEnv);
        float pitVal = pitchEnv.process(patch.pitchEnv);

        if (patch.glideTimeSec > 0.001f) {
            float coeff = 1.0f - std::exp(-1.0f / (patch.glideTimeSec * static_cast<float>(sampleRate) * 0.25f));
            currentPitch += (targetPitch - currentPitch) * coeff;
        } else {
            currentPitch = targetPitch;
        }

        if (driftRng.nextFloat() < 5.0f / static_cast<float>(sampleRate)) {
            driftTarget = driftRng.nextBipolar();
        }
        driftVal += (driftTarget - driftVal) * (6.0f / static_cast<float>(sampleRate));
        float instabSemi = driftVal * patch.instability * 0.55f;

        ModRoutingResult mod = ModulationMatrix::evaluate(
            patch.modMatrix, lfo1, lfo2, fltVal, pitVal, velocity, modWheel, randomSH, slowDrift
        );
        globalModAccum.degradation += mod.degradation;
        globalModAccum.reverb += mod.reverb;
        globalModAccum.chorus += mod.chorus;
        globalModAccum.noiseLevel += mod.noiseLevel;

        float totalPitchMod = pitchBendSemi
                            + pitVal * patch.pitchEnvAmountSemi
                            + mod.pitchSemi
                            + instabSemi;

        float sumL = 0.0f, sumR = 0.0f;
        for (int i = 0; i < 3; ++i) {
            float oL = 0.0f, oR = 0.0f;
            osc[static_cast<size_t>(i)].process(
                patch.osc[static_cast<size_t>(i)],
                currentPitch,
                totalPitchMod,
                mod.wtPos,
                mod.oscVolume,
                patch.synthMode,
                wtBank,
                sampleLib,
                oL, oR
            );
            sumL += oL;
            sumR += oR;
        }

        if (patch.droneLayer > 0.002f) {
            float fRoot = midiToFreq(currentPitch - 12.0f + instabSemi * 0.5f);
            float fFifth = fRoot * 1.4983f;
            dronePhase1 += fRoot / static_cast<float>(sampleRate);
            dronePhase2 += fFifth / static_cast<float>(sampleRate);
            if (dronePhase1 >= 1.0f) dronePhase1 -= 1.0f;
            if (dronePhase2 >= 1.0f) dronePhase2 -= 1.0f;
            float dr = (fastTanh(std::sin(kTwoPiF * dronePhase1) * 1.6f) * 0.65f
                      + std::sin(kTwoPiF * dronePhase2) * 0.35f) * patch.droneLayer * 0.45f;
            sumL += dr;
            sumR += dr;
        }

        filter.processStereo(sumL, sumR, patch.filter, fltVal, mod.filterCutoff, currentPitch);

        if (std::fabs(mod.pan) > 0.001f) {
            float pAng = (clampf(mod.pan, -1.0f, 1.0f) + 1.0f) * 0.25f * kPiF;
            sumL *= std::cos(pAng) * 1.414f;
            sumR *= std::sin(pAng) * 1.414f;
        }

        float velGain = lerpf(1.0f, velocity, patch.velocitySens);
        float instabAmp = 1.0f - std::fabs(driftVal) * patch.instability * 0.18f;
        float finalGain = ampVal * velGain * instabAmp * 0.38f;

        float mechClick = 0.0f;
        if (releaseClickAmp > 1e-5f) {
            mechClick = driftRng.nextBipolar() * releaseClickAmp;
            releaseClickAmp *= 0.985f;
        }

        outL = sumL * finalGain + mechClick;
        outR = sumR * finalGain + mechClick;
    }

private:
    double sampleRate = 44100.0;
    std::array<AbyssalOscillator, 3> osc;
    AbyssalFilter filter;
    ADSREnvelope ampEnv, filterEnv, pitchEnv;
    FastRng driftRng;

    bool active = false;
    bool sustained = false;
    int midiNote = 60;
    float currentPitch = 60.0f;
    float targetPitch = 60.0f;
    float velocity = 1.0f;
    uint64_t age = 0;
    float driftVal = 0.0f;
    float driftTarget = 0.0f;
    float dronePhase1 = 0.0f;
    float dronePhase2 = 0.0f;
    float releaseClickAmp = 0.0f;
};

} // namespace abyssal
