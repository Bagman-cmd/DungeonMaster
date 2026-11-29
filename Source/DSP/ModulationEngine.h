#pragma once

#include "DSPCommon.h"
#include <array>
#include <cmath>

namespace abyssal {

struct ADSRParams {
    float attack = 0.05f;
    float decay = 0.5f;
    float sustain = 0.7f;
    float release = 1.2f;
};

class ADSREnvelope {
public:
    enum class Stage { Idle, Attack, Decay, Sustain, Release };

    void prepare(double sr) noexcept { sampleRate = sr > 1000.0 ? sr : 44100.0; }
    void reset() noexcept { stage = Stage::Idle; value = 0.0f; }

    void noteOn() noexcept { stage = Stage::Attack; }
    void noteOff() noexcept { if (stage != Stage::Idle) stage = Stage::Release; }

    bool isActive() const noexcept { return stage != Stage::Idle; }
    float getValue() const noexcept { return value; }

    float process(const ADSRParams& p) noexcept {
        float sr = static_cast<float>(sampleRate);
        switch (stage) {
            case Stage::Idle:
                value = 0.0f;
                break;
            case Stage::Attack: {
                float atkSamples = std::max(1.0f, p.attack * sr);
                value += 1.0f / atkSamples;
                if (value >= 1.0f) {
                    value = 1.0f;
                    stage = Stage::Decay;
                }
                break;
            }
            case Stage::Decay: {
                float decSamples = std::max(1.0f, p.decay * sr);
                float coeff = 1.0f - std::exp(-4.5f / decSamples);
                value += (p.sustain - value) * coeff;
                if (std::fabs(value - p.sustain) < 0.0005f) {
                    value = p.sustain;
                    stage = Stage::Sustain;
                }
                break;
            }
            case Stage::Sustain:
                value += (p.sustain - value) * 0.002f;
                break;
            case Stage::Release: {
                float relSamples = std::max(1.0f, p.release * sr);
                float coeff = 1.0f - std::exp(-5.0f / relSamples);
                value -= value * coeff;
                if (value < 0.0002f) {
                    value = 0.0f;
                    stage = Stage::Idle;
                }
                break;
            }
        }
        return value;
    }

private:
    double sampleRate = 44100.0;
    Stage stage = Stage::Idle;
    float value = 0.0f;
};

enum class LFOShape : int {
    Sine = 0,
    Triangle,
    Saw,
    Square,
    SampleAndHold,
    SmoothRandom
};

struct LFOParams {
    int shape = 0;
    float rateHz = 0.15f;
    float depth = 0.3f;
};

class AbyssalLFO {
public:
    void prepare(double sr, uint32_t seed = 0x1F0001u) noexcept {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        rng.seed(seed);
        phase = 0.0f;
        shCurrent = 0.0f;
        shNext = rng.nextBipolar();
    }

    void reset() noexcept { phase = 0.0f; }

    float process(const LFOParams& p) noexcept {
        float rate = clampf(p.rateHz, 0.005f, 30.0f);
        float inc = rate / static_cast<float>(sampleRate);
        phase += inc;
        if (phase >= 1.0f) {
            phase -= 1.0f;
            shPrev = shCurrent;
            shCurrent = shNext;
            shNext = rng.nextBipolar();
        }

        float raw = 0.0f;
        switch (static_cast<LFOShape>(std::clamp(p.shape, 0, 5))) {
            case LFOShape::Sine:
                raw = std::sin(kTwoPiF * phase);
                break;
            case LFOShape::Triangle:
                raw = (phase < 0.5f) ? (phase * 4.0f - 1.0f) : (3.0f - phase * 4.0f);
                break;
            case LFOShape::Saw:
                raw = 2.0f * phase - 1.0f;
                break;
            case LFOShape::Square:
                raw = (phase < 0.5f) ? 1.0f : -1.0f;
                break;
            case LFOShape::SampleAndHold:
                raw = shCurrent;
                break;
            case LFOShape::SmoothRandom: {
                float t = phase * phase * (3.0f - 2.0f * phase);
                raw = lerpf(shCurrent, shNext, t);
                break;
            }
        }
        lastValue = raw * p.depth;
        return lastValue;
    }

    float getValue() const noexcept { return lastValue; }

private:
    double sampleRate = 44100.0;
    float phase = 0.0f;
    float shPrev = 0.0f, shCurrent = 0.0f, shNext = 0.0f;
    float lastValue = 0.0f;
    FastRng rng;
};

enum class ModSource : int {
    None = 0,
    LFO1,
    LFO2,
    FilterEnv,
    PitchEnv,
    Velocity,
    ModWheel,
    RandomSH,
    SlowDrift
};

enum class ModDest : int {
    None = 0,
    Pitch,
    FilterCutoff,
    OscVolume,
    Pan,
    WavetablePos,
    NoiseLevel,
    Degradation,
    Reverb,
    Chorus
};

struct ModSlot {
    int source = 0;
    int dest = 0;
    float amount = 0.0f;
};

struct ModRoutingResult {
    float pitchSemi = 0.0f;
    float filterCutoff = 0.0f;
    float oscVolume = 0.0f;
    float pan = 0.0f;
    float wtPos = 0.0f;
    float noiseLevel = 0.0f;
    float degradation = 0.0f;
    float reverb = 0.0f;
    float chorus = 0.0f;
};

class ModulationMatrix {
public:
    static constexpr int kNumSlots = 8;

    static ModRoutingResult evaluate(const std::array<ModSlot, kNumSlots>& slots,
                                     float lfo1, float lfo2,
                                     float filterEnv, float pitchEnv,
                                     float velocity, float modWheel,
                                     float randomSH, float slowDrift) noexcept {
        ModRoutingResult r{};
        for (const auto& s : slots) {
            if (s.source == 0 || s.dest == 0 || std::fabs(s.amount) < 1e-4f) continue;
            float srcVal = 0.0f;
            switch (static_cast<ModSource>(s.source)) {
                case ModSource::LFO1:      srcVal = lfo1; break;
                case ModSource::LFO2:      srcVal = lfo2; break;
                case ModSource::FilterEnv: srcVal = filterEnv; break;
                case ModSource::PitchEnv:  srcVal = pitchEnv; break;
                case ModSource::Velocity:  srcVal = velocity; break;
                case ModSource::ModWheel:  srcVal = modWheel; break;
                case ModSource::RandomSH:  srcVal = randomSH; break;
                case ModSource::SlowDrift: srcVal = slowDrift; break;
                default: break;
            }
            float val = srcVal * s.amount;
            switch (static_cast<ModDest>(s.dest)) {
                case ModDest::Pitch:        r.pitchSemi += val * 12.0f; break;
                case ModDest::FilterCutoff: r.filterCutoff += val; break;
                case ModDest::OscVolume:    r.oscVolume += val; break;
                case ModDest::Pan:          r.pan += val; break;
                case ModDest::WavetablePos: r.wtPos += val; break;
                case ModDest::NoiseLevel:   r.noiseLevel += val; break;
                case ModDest::Degradation:  r.degradation += val; break;
                case ModDest::Reverb:       r.reverb += val; break;
                case ModDest::Chorus:       r.chorus += val; break;
                default: break;
            }
        }
        return r;
    }
};

} // namespace abyssal
