#pragma once

#include "AbyssalSynth.h"
#include <vector>
#include <array>

namespace abyssal {

enum class ForgottenGenMode : int {
    DarkDrone = 0,
    MedievalKeys,
    HauntedOrgan,
    AncientSynth,
    FrozenAtmosphere,
    DamagedTape,
    BlackAmbient,
    DungeonExploration,
    ForgottenCathedral,
    ExperimentalDarkness
};

enum class GenStrength : int {
    Subtle = 0,
    Deep,
    Chaos
};

enum class GenSection : int {
    All = 0,
    Oscillators,
    FilterAndEnv,
    Degradation,
    Atmosphere
};

struct ForgottenGenParams {
    float darkness = 65.0f;
    float melancholy = 60.0f;
    float ancient = 55.0f;
    float degradation = 40.0f;
    float dissonance = 25.0f;
    float atmosphere = 70.0f;
    float density = 55.0f;
    float instability = 35.0f;
    float coldness = 45.0f;
    float reverbDepth = 70.0f;
    ForgottenGenMode mode = ForgottenGenMode::DarkDrone;
    GenStrength strength = GenStrength::Deep;
};

struct ParameterLocks {
    bool lockOscillators = false;
    bool lockFilter = false;
    bool lockEnvelopes = false;
    bool lockModulation = false;
    bool lockRuins = false;
    bool lockCathedral = false;
    bool lockTape = false;
    bool lockFrost = false;
    bool lockEffects = false;
};

class ForgottenGenerator {
public:
    explicit ForgottenGenerator(uint32_t seed = 0xF086077Eu) : rng(seed) {}

    void pushUndo(const AbyssalPatchState& current) {
        if (undoStack.size() >= 32) undoStack.erase(undoStack.begin());
        undoStack.push_back(current);
    }

    bool canUndo() const noexcept { return !undoStack.empty(); }

    AbyssalPatchState undo(const AbyssalPatchState& fallback) {
        if (undoStack.empty()) return fallback;
        AbyssalPatchState prev = undoStack.back();
        undoStack.pop_back();
        return prev;
    }

    AbyssalPatchState generate(const AbyssalPatchState& current,
                               const ForgottenGenParams& gp,
                               const ParameterLocks& locks,
                               GenSection section = GenSection::All) {
        pushUndo(current);
        AbyssalPatchState p = current;

        float blend = (gp.strength == GenStrength::Subtle) ? 0.30f
                    : (gp.strength == GenStrength::Deep)   ? 0.85f : 1.0f;
        float chaosMul = (gp.strength == GenStrength::Chaos) ? 1.45f : 1.0f;

        float dark = clampf(gp.darkness * 0.01f, 0.0f, 1.0f);
        float mel  = clampf(gp.melancholy * 0.01f, 0.0f, 1.0f);
        float anc  = clampf(gp.ancient * 0.01f, 0.0f, 1.0f);
        float deg  = clampf(gp.degradation * 0.01f, 0.0f, 1.0f);
        float diss = clampf(gp.dissonance * 0.01f, 0.0f, 1.0f);
        float atmo = clampf(gp.atmosphere * 0.01f, 0.0f, 1.0f);
        float dens = clampf(gp.density * 0.01f, 0.0f, 1.0f);
        float inst = clampf(gp.instability * 0.01f, 0.0f, 1.0f);
        float cold = clampf(gp.coldness * 0.01f, 0.0f, 1.0f);
        float revD = clampf(gp.reverbDepth * 0.01f, 0.0f, 1.0f);

        auto r01 = [this]() noexcept { return rng.nextFloat(); };
        auto rRange = [this](float lo, float hi) noexcept { return lo + rng.nextFloat() * (hi - lo); };
        auto blendF = [blend](float oldV, float newV) noexcept { return lerpf(oldV, newV, blend); };

        const int darkIntervals[] = { 0, -12, 7, 3, -5, 12, 6, 1 };
        int maxIntervalIdx = (diss > 0.55f) ? 7 : ((mel > 0.5f) ? 5 : 2);

        bool doOsc = (section == GenSection::All || section == GenSection::Oscillators) && !locks.lockOscillators;
        bool doFlt = (section == GenSection::All || section == GenSection::FilterAndEnv) && !locks.lockFilter;
        bool doEnv = (section == GenSection::All || section == GenSection::FilterAndEnv) && !locks.lockEnvelopes;
        bool doMod = (section == GenSection::All || section == GenSection::FilterAndEnv) && !locks.lockModulation;
        bool doDeg = (section == GenSection::All || section == GenSection::Degradation);
        bool doAtm = (section == GenSection::All || section == GenSection::Atmosphere);

        if (doOsc) {
            switch (gp.mode) {
                case ForgottenGenMode::DamagedTape:         p.voice.synthMode = SynthMode::DegradedTape; break;
                case ForgottenGenMode::AncientSynth:        p.voice.synthMode = SynthMode::OldKeyboard; break;
                case ForgottenGenMode::MedievalKeys:
                case ForgottenGenMode::HauntedOrgan:
                case ForgottenGenMode::ForgottenCathedral:  p.voice.synthMode = SynthMode::MedievalTexture; break;
                case ForgottenGenMode::FrozenAtmosphere:
                case ForgottenGenMode::ExperimentalDarkness:p.voice.synthMode = SynthMode::HauntedDigital; break;
                default: p.voice.synthMode = (anc > 0.6f) ? SynthMode::AncientAnalog : SynthMode::MedievalTexture; break;
            }

            for (int i = 0; i < 3; ++i) {
                auto& o = p.voice.osc[static_cast<size_t>(i)];
                if (gp.strength != GenStrength::Subtle || r01() < 0.45f) {
                    if (gp.mode == ForgottenGenMode::HauntedOrgan || gp.mode == ForgottenGenMode::ForgottenCathedral) {
                        o.engineType = (i == 2) ? static_cast<int>(OscEngineType::Sample) : static_cast<int>(OscEngineType::Additive);
                        o.waveform = WavetableBank::MedievalOrgan;
                        o.sampleIndex = SampleLibrary::ChurchOrgan;
                    } else if (gp.mode == ForgottenGenMode::MedievalKeys) {
                        o.engineType = (i == 0) ? static_cast<int>(OscEngineType::PluckedString)
                                     : (i == 1 ? static_cast<int>(OscEngineType::MedievalWind) : static_cast<int>(OscEngineType::Sample));
                        o.waveform = (r01() < 0.5f) ? 0 : 4;
                        o.sampleIndex = (r01() < 0.5f) ? SampleLibrary::MedievalLute : SampleLibrary::AncientPiano;
                    } else if (gp.mode == ForgottenGenMode::DarkDrone || gp.mode == ForgottenGenMode::BlackAmbient) {
                        o.engineType = (i == 2) ? static_cast<int>(OscEngineType::Granular) : static_cast<int>(OscEngineType::Wavetable);
                        o.waveform = (i == 0) ? WavetableBank::SubAbyss : WavetableBank::AbyssalDrone;
                        o.sampleIndex = (r01() < 0.5f) ? SampleLibrary::DistantDrones : SampleLibrary::StoneAmbience;
                    } else if (gp.mode == ForgottenGenMode::FrozenAtmosphere) {
                        o.engineType = (i == 2) ? static_cast<int>(OscEngineType::Sample) : static_cast<int>(OscEngineType::Wavetable);
                        o.waveform = (i == 0) ? WavetableBank::HauntedChoir : WavetableBank::IronCathedral;
                        o.sampleIndex = SampleLibrary::Wind;
                    } else {
                        o.engineType = static_cast<int>(rng.nextU32() % (gp.strength == GenStrength::Chaos ? 7 : 5));
                        o.waveform = static_cast<int>(5 + (rng.nextU32() % 9));
                        o.sampleIndex = static_cast<int>(rng.nextU32() % SampleLibrary::kNumSamples);
                    }
                }

                o.octave = (i == 0) ? (dark > 0.55f ? -1 : 0) : (i == 1 ? 0 : (r01() < 0.5f ? -1 : 1));
                o.semitone = (i == 0) ? 0 : darkIntervals[rng.nextU32() % static_cast<uint32_t>(maxIntervalIdx + 1)];
                o.fineCents = blendF(o.fineCents, rRange(-18.0f, 18.0f) * (0.4f + inst * 0.9f + diss * 0.6f));
                o.detune = blendF(o.detune, clampf(0.08f + dens * 0.45f + diss * 0.25f, 0.0f, 0.85f));
                o.unisonVoices = (i == 0) ? std::clamp(1 + static_cast<int>(dens * 4.5f), 1, 7) : (dens > 0.55f ? 3 : 1);
                o.level = blendF(o.level, (i == 0) ? rRange(0.65f, 0.95f) : rRange(0.25f, 0.72f) * (0.5f + dens * 0.5f));
                o.wtPosition = blendF(o.wtPosition, rRange(0.1f, 0.85f));
                o.subLevel = blendF(o.subLevel, (i == 0) ? (dark * 0.55f) : 0.0f);
                o.noiseLevel = blendF(o.noiseLevel, (i == 2) ? (deg * 0.28f + atmo * 0.15f) : 0.0f);
                o.pan = (i == 0) ? 0.0f : (i == 1 ? -0.35f : 0.35f);
            }
        }

        if (doFlt) {
            p.voice.filter.type = (dark > 0.45f) ? static_cast<int>(FilterType::Ladder24) : static_cast<int>(FilterType::SVF_Dark);
            float targetCut = 3800.0f * std::pow(0.09f, dark) * rRange(0.75f, 1.35f);
            p.voice.filter.cutoffHz = blendF(p.voice.filter.cutoffHz, clampf(targetCut, 140.0f, 6500.0f));
            p.voice.filter.resonance = blendF(p.voice.filter.resonance, clampf(0.12f + diss * 0.35f + r01() * 0.20f, 0.05f, 0.72f));
            p.voice.filter.drive = blendF(p.voice.filter.drive, clampf(0.12f + anc * 0.45f + deg * 0.25f, 0.0f, 0.85f));
            p.voice.filter.envAmount = blendF(p.voice.filter.envAmount, rRange(0.15f, 0.65f));
        }

        if (doEnv) {
            bool isKey = (gp.mode == ForgottenGenMode::MedievalKeys);
            bool isDrone = (gp.mode == ForgottenGenMode::DarkDrone || gp.mode == ForgottenGenMode::BlackAmbient || gp.mode == ForgottenGenMode::FrozenAtmosphere);
            p.voice.ampEnv.attack  = blendF(p.voice.ampEnv.attack,  isKey ? rRange(0.005f, 0.04f) : (isDrone ? rRange(1.2f, 4.5f) : rRange(0.08f, 1.2f)));
            p.voice.ampEnv.decay   = blendF(p.voice.ampEnv.decay,   isKey ? rRange(0.4f, 1.8f) : rRange(1.0f, 3.5f));
            p.voice.ampEnv.sustain = blendF(p.voice.ampEnv.sustain, isKey ? rRange(0.15f, 0.45f) : rRange(0.65f, 0.95f));
            p.voice.ampEnv.release = blendF(p.voice.ampEnv.release, isKey ? rRange(0.8f, 2.8f) : rRange(2.2f, 7.5f));
            p.voice.filterEnv.attack = blendF(p.voice.filterEnv.attack, p.voice.ampEnv.attack * 1.15f);
            p.voice.filterEnv.decay  = blendF(p.voice.filterEnv.decay, rRange(0.5f, 3.0f));
            p.voice.filterEnv.sustain = blendF(p.voice.filterEnv.sustain, rRange(0.2f, 0.6f));
            p.voice.filterEnv.release = blendF(p.voice.filterEnv.release, p.voice.ampEnv.release);
        }

        if (doMod) {
            p.lfo1.rateHz = blendF(p.lfo1.rateHz, rRange(0.02f, 0.35f) * chaosMul);
            p.lfo1.depth  = blendF(p.lfo1.depth, clampf(0.15f + atmo * 0.45f, 0.0f, 0.9f));
            p.lfo2.rateHz = blendF(p.lfo2.rateHz, rRange(0.01f, 0.18f));
            p.lfo2.depth  = blendF(p.lfo2.depth, clampf(0.15f + inst * 0.50f, 0.0f, 0.9f));
            p.voice.modMatrix[0] = { static_cast<int>(ModSource::LFO1), static_cast<int>(ModDest::FilterCutoff), 0.25f + atmo * 0.25f };
            p.voice.modMatrix[1] = { static_cast<int>(ModSource::LFO2), static_cast<int>(ModDest::WavetablePos), 0.35f };
            p.voice.modMatrix[2] = { static_cast<int>(ModSource::SlowDrift), static_cast<int>(ModDest::Pitch), 0.04f + inst * 0.08f };
        }

        if (doDeg) {
            if (!locks.lockRuins) {
                p.ruins.ruinsAmount = blendF(p.ruins.ruinsAmount, clampf(deg * 0.85f * chaosMul, 0.0f, 0.95f));
                p.ruins.pitchDrift = blendF(p.ruins.pitchDrift, clampf(inst * 0.70f, 0.0f, 0.9f));
                p.ruins.crackleAmount = blendF(p.ruins.crackleAmount, clampf(deg * 0.55f + anc * 0.25f, 0.0f, 0.85f));
                p.ruins.dustAmount = blendF(p.ruins.dustAmount, clampf(deg * 0.50f + anc * 0.25f, 0.0f, 0.80f));
                p.ruins.digitalCorruption = blendF(p.ruins.digitalCorruption, (gp.mode == ForgottenGenMode::ExperimentalDarkness ? deg * 0.75f : deg * 0.25f));
                p.ruins.signalDecay = blendF(p.ruins.signalDecay, clampf(deg * 0.45f, 0.0f, 0.8f));
                p.ruins.frequencyLoss = blendF(p.ruins.frequencyLoss, clampf(dark * 0.45f + deg * 0.35f, 0.0f, 0.85f));
            }
            if (!locks.lockTape) {
                p.tape.tapeAmount = blendF(p.tape.tapeAmount, clampf(deg * 0.75f + anc * 0.35f, 0.0f, 0.95f));
                p.tape.model = (deg > 0.65f) ? static_cast<int>(TapeModel::ForgottenArchive)
                             : (anc > 0.5f ? static_cast<int>(TapeModel::DamagedReel) : static_cast<int>(TapeModel::OldCassette));
                p.tape.wow = blendF(p.tape.wow, clampf(inst * 0.65f + deg * 0.25f, 0.0f, 0.9f));
                p.tape.flutter = blendF(p.tape.flutter, clampf(inst * 0.45f, 0.0f, 0.8f));
                p.tape.saturation = blendF(p.tape.saturation, clampf(0.20f + anc * 0.45f + deg * 0.25f, 0.0f, 0.9f));
                p.tape.hiss = blendF(p.tape.hiss, clampf(deg * 0.45f, 0.0f, 0.75f));
            }
        }

        if (doAtm) {
            if (!locks.lockCathedral) {
                p.cathedral.cathedralAmount = blendF(p.cathedral.cathedralAmount, clampf(revD * 0.85f, 0.10f, 0.92f));
                p.cathedral.size = blendF(p.cathedral.size, clampf(0.45f + revD * 0.50f, 0.25f, 0.98f));
                p.cathedral.reverbTime = blendF(p.cathedral.reverbTime, clampf(0.45f + revD * 0.48f, 0.25f, 0.96f));
                p.cathedral.darkness = blendF(p.cathedral.darkness, clampf(0.35f + dark * 0.55f, 0.15f, 0.95f));
                p.cathedral.infiniteSustain = (gp.mode == ForgottenGenMode::DarkDrone || gp.mode == ForgottenGenMode::ForgottenCathedral) && (revD > 0.88f);
                p.cathedral.convMix = blendF(p.cathedral.convMix, clampf(revD * 0.55f, 0.0f, 0.75f));
            }
            if (!locks.lockFrost) {
                p.frost.frostAmount = blendF(p.frost.frostAmount, clampf(cold * 0.85f, 0.0f, 0.92f));
                p.frost.iceResonance = blendF(p.frost.iceResonance, clampf(cold * 0.65f, 0.0f, 0.85f));
                p.frost.windAmount = blendF(p.frost.windAmount, clampf(cold * atmo * 0.55f, 0.0f, 0.75f));
                p.frost.temperature = blendF(p.frost.temperature, clampf(1.0f - cold, 0.05f, 0.95f));
            }
            if (!locks.lockEffects) {
                p.fx.chorusMix = blendF(p.fx.chorusMix, clampf(mel * 0.45f, 0.0f, 0.65f));
                p.fx.delayMix = blendF(p.fx.delayMix, clampf(atmo * 0.35f, 0.0f, 0.55f));
                p.fx.delayTimeSec = blendF(p.fx.delayTimeSec, rRange(0.28f, 0.75f));
                p.fx.masterDarkness = blendF(p.fx.masterDarkness, clampf(dark * 0.55f, 0.05f, 0.80f));
            }
            p.macros.darkness = dark * 0.65f;
            p.macros.decay = deg * 0.60f;
            p.macros.ruins = deg * 0.55f;
            p.macros.frost = cold * 0.65f;
            p.macros.depth = revD * 0.70f;
            p.macros.ancient = anc * 0.65f;
            p.macros.drone = (gp.mode == ForgottenGenMode::DarkDrone || gp.mode == ForgottenGenMode::BlackAmbient) ? 0.55f : (atmo * 0.25f);
            p.macros.instability = inst * 0.60f;
            p.macros.dust = deg * 0.50f;
            p.macros.voidMacro = atmo * dark * 0.65f;
            p.macros.masterRuins = p.ruins.ruinsAmount;
            p.macros.masterCathedral = p.cathedral.cathedralAmount;
            p.macros.masterTape = p.tape.tapeAmount;
            p.macros.masterFrost = p.frost.frostAmount;
            p.macros.masterForgotten = mel * 0.65f;
        }

        return p;
    }

private:
    FastRng rng;
    std::vector<AbyssalPatchState> undoStack;
};

} // namespace abyssal
