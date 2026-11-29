#pragma once

#include "DSPCommon.h"
#include "WavetableBank.h"
#include "SampleLibrary.h"
#include "AbyssalVoice.h"
#include "RuinsEngine.h"
#include "CathedralEngine.h"
#include "TapeCorruptionEngine.h"
#include "FrostEngine.h"
#include "EffectsRack.h"
#include "OldSchoolKeyboard.h"
#include <array>
#include <vector>

namespace abyssal {

enum class VoicePlayMode : int {
    Poly16 = 0,
    Mono,
    Legato
};

struct DungeonMacros {
    float darkness = 0.0f;
    float decay = 0.0f;
    float ruins = 0.0f;
    float frost = 0.0f;
    float depth = 0.0f;
    float ancient = 0.0f;
    float drone = 0.0f;
    float instability = 0.0f;
    float dust = 0.0f;
    float voidMacro = 0.0f;

    float masterRuins = 0.0f;
    float masterCathedral = 0.0f;
    float masterTape = 0.0f;
    float masterFrost = 0.0f;
    float masterForgotten = 0.0f;
};

struct AbyssalPatchState {
    VoicePlayMode playMode = VoicePlayMode::Poly16;
    VoicePatch voice{};
    LFOParams lfo1{ 0, 0.12f, 0.30f };
    LFOParams lfo2{ 5, 0.04f, 0.25f };
    RuinsParams ruins{};
    CathedralParams cathedral{};
    TapeCorruptionParams tape{};
    FrostParams frost{};
    EffectsParams fx{};
    OldSchoolParams oldSchool{};
    DungeonMacros macros{};
};

class AbyssalSynth {
public:
    static constexpr int kMaxVoices = 16;

    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        for (int i = 0; i < kMaxVoices; ++i) {
            voices[static_cast<size_t>(i)].prepare(sampleRate, static_cast<uint32_t>(i));
        }
        lfo1.prepare(sampleRate, 0x1F0001u);
        lfo2.prepare(sampleRate, 0x1F0002u);
        shLfo.prepare(sampleRate, 0x1F0003u);
        slowDriftLfo.prepare(sampleRate, 0x1F0004u);
        ruinsEngine.prepare(sampleRate);
        cathedralEngine.prepare(sampleRate);
        tapeEngine.prepare(sampleRate);
        frostEngine.prepare(sampleRate);
        oldSchoolEngine.prepare(sampleRate);
        effectsRack.prepare(sampleRate);
        reset();
    }

    void reset() noexcept {
        for (auto& v : voices) v.reset();
        ruinsEngine.reset();
        cathedralEngine.reset();
        tapeEngine.reset();
        frostEngine.reset();
        oldSchoolEngine.reset();
        effectsRack.reset();
        sustainPedalDown = false;
        pitchBendSemi = 0.0f;
        modWheel = 0.0f;
        lastPlayedPitch = -1.0f;
        monoStackCount = 0;
        rrCounter = 0;
    }

    SampleLibrary& getSampleLibrary() noexcept { return sampleLib; }
    const SampleLibrary& getSampleLibrary() const noexcept { return sampleLib; }

    void noteOn(int midiNote, float velocity, VoicePlayMode mode, const VoicePatch* patch = nullptr) noexcept {
        if (velocity <= 0.0f) {
            noteOff(midiNote, mode, patch ? patch->synthMode : SynthMode::AncientAnalog);
            return;
        }
        ++rrCounter;
        if (mode == VoicePlayMode::Mono || mode == VoicePlayMode::Legato) {
            if (monoStackCount < 16) monoNoteStack[monoStackCount++] = midiNote;
            bool isLegato = (mode == VoicePlayMode::Legato) && voices[0].isActive();
            float startPitch = voices[0].isActive() ? voices[0].getCurrentPitch() : lastPlayedPitch;
            voices[0].startNote(midiNote, velocity, isLegato, startPitch, patch, rrCounter);
            lastPlayedPitch = static_cast<float>(midiNote);
            return;
        }

        int chosen = -1;
        for (int i = 0; i < kMaxVoices; ++i) {
            if (voices[static_cast<size_t>(i)].isActive() && voices[static_cast<size_t>(i)].getNote() == midiNote) {
                chosen = i;
                break;
            }
        }
        if (chosen < 0) {
            for (int i = 0; i < kMaxVoices; ++i) {
                if (!voices[static_cast<size_t>(i)].isActive()) {
                    chosen = i;
                    break;
                }
            }
        }
        if (chosen < 0) {
            uint64_t oldestAge = 0;
            chosen = 0;
            for (int i = 0; i < kMaxVoices; ++i) {
                if (voices[static_cast<size_t>(i)].getAge() > oldestAge) {
                    oldestAge = voices[static_cast<size_t>(i)].getAge();
                    chosen = i;
                }
            }
        }

        voices[static_cast<size_t>(chosen)].startNote(midiNote, velocity, false, lastPlayedPitch, patch, rrCounter);
        lastPlayedPitch = static_cast<float>(midiNote);
    }

    void noteOff(int midiNote, VoicePlayMode mode, SynthMode synthMode = SynthMode::AncientAnalog) noexcept {
        if (mode == VoicePlayMode::Mono || mode == VoicePlayMode::Legato) {
            for (int i = 0; i < monoStackCount; ++i) {
                if (monoNoteStack[i] == midiNote) {
                    for (int j = i; j < monoStackCount - 1; ++j) monoNoteStack[j] = monoNoteStack[j + 1];
                    --monoStackCount;
                    break;
                }
            }
            if (monoStackCount > 0) {
                int prevNote = monoNoteStack[monoStackCount - 1];
                voices[0].startNote(prevNote, 0.8f, mode == VoicePlayMode::Legato, voices[0].getCurrentPitch(), nullptr, ++rrCounter);
            } else {
                voices[0].stopNote(sustainPedalDown, synthMode);
            }
            return;
        }

        for (auto& v : voices) {
            if (v.isActive() && v.getNote() == midiNote) {
                v.stopNote(sustainPedalDown, synthMode);
            }
        }
    }

    void setSustainPedal(bool down, SynthMode synthMode = SynthMode::AncientAnalog) noexcept {
        sustainPedalDown = down;
        if (!down) {
            for (auto& v : voices) v.releaseSustain(synthMode);
        }
    }

    void setPitchBend(float normalizedMinus1To1, float rangeSemitones = 2.0f) noexcept {
        pitchBendSemi = clampf(normalizedMinus1To1, -1.0f, 1.0f) * rangeSemitones;
    }

    void setModWheel(float val01) noexcept {
        modWheel = clampf(val01, 0.0f, 1.0f);
    }

    void allNotesOff() noexcept {
        sustainPedalDown = false;
        monoStackCount = 0;
        for (auto& v : voices) v.stopNote(false);
    }

    void processBlock(const AbyssalPatchState& state, float* outL, float* outR, int numSamples) noexcept {
        VoicePatch vp = state.voice;
        RuinsParams rp = state.ruins;
        CathedralParams cp = state.cathedral;
        TapeCorruptionParams tp = state.tape;
        FrostParams fp = state.frost;
        EffectsParams fx = state.fx;
        const auto& m = state.macros;

        // Clean additive macro mapping: preset's own engine amounts are preserved without forced mud!
        vp.droneLayer = clampf(vp.droneLayer + m.drone * 0.75f + m.voidMacro * 0.25f, 0.0f, 1.0f);
        vp.instability = clampf(vp.instability + m.instability * 0.55f + m.ancient * 0.12f + m.masterForgotten * 0.15f, 0.0f, 1.0f);
        vp.filter.cutoffHz = clampf(vp.filter.cutoffHz * std::pow(0.32f, m.darkness * 0.65f + m.voidMacro * 0.25f), 60.0f, 18000.0f);
        vp.filter.drive = clampf(vp.filter.drive + m.ancient * 0.20f, 0.0f, 1.0f);

        rp.ruinsAmount = clampf(rp.ruinsAmount + m.ruins * 0.65f + m.masterRuins * 0.75f, 0.0f, 1.0f);
        rp.decayMacro = clampf(rp.decayMacro + m.decay * 0.85f, 0.0f, 1.0f);
        rp.dustAmount = clampf(rp.dustAmount + m.dust * 0.75f, 0.0f, 1.0f);
        rp.crackleAmount = clampf(rp.crackleAmount + m.dust * 0.65f + m.ancient * 0.15f, 0.0f, 1.0f);
        rp.pitchDrift = clampf(rp.pitchDrift + m.instability * 0.40f, 0.0f, 1.0f);

        tp.tapeAmount = clampf(tp.tapeAmount + m.masterTape * 0.75f + m.ancient * 0.20f, 0.0f, 1.0f);
        tp.tapeAge = clampf(tp.tapeAge + m.ancient * 0.35f + m.decay * 0.30f, 0.0f, 1.0f);
        tp.wow = clampf(tp.wow + m.instability * 0.35f, 0.0f, 1.0f);

        fp.frostAmount = clampf(fp.frostAmount + m.frost * 0.65f + m.masterFrost * 0.75f, 0.0f, 1.0f);
        fp.coldFilter = clampf(fp.coldFilter + m.frost * 0.30f, 0.0f, 1.0f);

        cp.cathedralAmount = clampf(cp.cathedralAmount + m.depth * 0.45f + m.masterCathedral * 0.65f + m.voidMacro * 0.22f, 0.0f, 1.0f);
        cp.size = clampf(cp.size + m.depth * 0.20f + m.voidMacro * 0.15f, 0.0f, 1.0f);
        cp.reverbTime = clampf(cp.reverbTime + m.depth * 0.20f + m.masterForgotten * 0.15f, 0.0f, 0.99f);
        cp.darkness = clampf(cp.darkness + m.darkness * 0.35f + m.voidMacro * 0.25f, 0.0f, 1.0f);

        fx.masterDarkness = clampf(fx.masterDarkness + m.darkness * 0.45f + m.voidMacro * 0.25f, 0.0f, 1.0f);
        fx.noiseGenLevel = clampf(fx.noiseGenLevel + m.dust * 0.22f, 0.0f, 1.0f);
        fx.hallReverbMix = clampf(fx.hallReverbMix + m.masterForgotten * 0.22f, 0.0f, 1.0f);

        LFOParams shParams{ static_cast<int>(LFOShape::SampleAndHold), 1.8f + m.instability * 6.0f, 1.0f };
        LFOParams driftParams{ static_cast<int>(LFOShape::SmoothRandom), 0.035f, 1.0f };

        for (int n = 0; n < numSamples; ++n) {
            float l1 = lfo1.process(state.lfo1);
            float l2 = lfo2.process(state.lfo2);
            float sh = shLfo.process(shParams);
            float dr = slowDriftLfo.process(driftParams);

            float mixL = 0.0f, mixR = 0.0f;
            ModRoutingResult globalMod{};
            int activeCount = 0;

            for (int v = 0; v < kMaxVoices; ++v) {
                if (voices[static_cast<size_t>(v)].isActive()) {
                    float vL = 0.0f, vR = 0.0f;
                    voices[static_cast<size_t>(v)].process(
                        vp, wtBank, sampleLib,
                        l1, l2, sh, dr,
                        pitchBendSemi, modWheel,
                        vL, vR, globalMod
                    );
                    mixL += vL;
                    mixR += vR;
                    ++activeCount;
                }
            }

            if (activeCount > 1) {
                float invCount = 1.0f / static_cast<float>(activeCount);
                globalMod.degradation *= invCount;
                globalMod.reverb *= invCount;
                globalMod.chorus *= invCount;
                globalMod.noiseLevel *= invCount;
            }

            oldSchoolEngine.processStereo(mixL, mixR, state.oldSchool);
            ruinsEngine.processStereo(mixL, mixR, rp, globalMod.degradation);
            tapeEngine.processStereo(mixL, mixR, tp, globalMod.degradation);
            frostEngine.processStereo(mixL, mixR, fp);
            cathedralEngine.processStereo(mixL, mixR, cp, globalMod.reverb);
            effectsRack.processStereo(mixL, mixR, fx, globalMod.chorus, globalMod.noiseLevel, globalMod.reverb);

            outL[n] = mixL;
            outR[n] = mixR;
        }
    }

    int getActiveVoiceCount() const noexcept {
        int c = 0;
        for (const auto& v : voices) if (v.isActive()) ++c;
        return c;
    }

private:
    double sampleRate = 44100.0;
    WavetableBank wtBank;
    SampleLibrary sampleLib;
    std::array<AbyssalVoice, kMaxVoices> voices;

    AbyssalLFO lfo1, lfo2, shLfo, slowDriftLfo;
    RuinsEngine ruinsEngine;
    CathedralEngine cathedralEngine;
    TapeCorruptionEngine tapeEngine;
    FrostEngine frostEngine;
    OldSchoolKeyboardDSP oldSchoolEngine;
    EffectsRack effectsRack;

    bool sustainPedalDown = false;
    float pitchBendSemi = 0.0f;
    float modWheel = 0.0f;
    float lastPlayedPitch = -1.0f;
    int monoNoteStack[16] = {};
    int monoStackCount = 0;
    uint32_t rrCounter = 0;
};

} // namespace abyssal
