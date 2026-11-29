#pragma once

#include "DSPCommon.h"
#include <array>
#include <cmath>
#include <vector>

namespace abyssal {

struct CathedralParams {
    float cathedralAmount = 0.45f;
    float size = 0.78f;
    float reverbTime = 0.72f;
    float earlyReflections = 0.45f;
    float lateReflections = 0.80f;
    float diffusion = 0.75f;
    float damping = 0.65f;
    float preDelayMs = 35.0f;
    float width = 0.85f;
    float distance = 0.45f;
    float darkness = 0.60f;
    float lowFreqResonance = 0.40f;
    float lowCutHz = 45.0f;
    float highCutHz = 4200.0f;
    bool infiniteSustain = false;
    float convMix = 0.0f;
};

class CathedralEngine {
public:
    static constexpr int kNumFdnLines = 8;
    static constexpr int kNumDiffusers = 4;

    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        double scale = sampleRate / 44100.0;

        preDelayL.prepare(static_cast<int>(sampleRate * 0.30) + 16);
        preDelayR.prepare(static_cast<int>(sampleRate * 0.30) + 16);

        static constexpr int kBaseFdn[kNumFdnLines] = { 1657, 1987, 2341, 2749, 3163, 3581, 4093, 4637 };
        for (int i = 0; i < kNumFdnLines; ++i) {
            baseFdnSamples[i] = static_cast<float>(kBaseFdn[i] * scale);
            fdnLines[i].prepare(static_cast<int>(baseFdnSamples[i] * 2.2f) + 64);
            dampFilters[i].reset();
            lfoPhases[i] = static_cast<float>(i) * 0.125f;
        }

        static constexpr int kBaseDiff[kNumDiffusers] = { 197, 331, 523, 739 };
        for (int i = 0; i < kNumDiffusers; ++i) {
            diffSamples[i] = static_cast<float>(kBaseDiff[i] * scale);
            diffL[i].prepare(static_cast<int>(diffSamples[i] * 1.5f) + 32);
            diffR[i].prepare(static_cast<int>(diffSamples[i] * 1.5f) + 32);
        }

        earlyLineL.prepare(static_cast<int>(sampleRate * 0.25) + 16);
        earlyLineR.prepare(static_cast<int>(sampleRate * 0.25) + 16);

        irTaps.clear();
        FastRng rng(0xCA7ED8A1u);
        for (int i = 0; i < 24; ++i) {
            float dMs = 12.0f + i * 7.5f + rng.nextFloat() * 4.0f;
            float g = std::exp(-dMs / 95.0f) * (i % 2 == 0 ? 1.0f : -0.88f) * 0.22f;
            irTaps.push_back({ dMs * 0.001f * static_cast<float>(sampleRate), g });
        }

        reset();
    }

    void reset() noexcept {
        preDelayL.reset(); preDelayR.reset();
        earlyLineL.reset(); earlyLineR.reset();
        for (auto& d : fdnLines) d.reset();
        for (auto& d : diffL) d.reset();
        for (auto& d : diffR) d.reset();
        for (auto& f : dampFilters) f.reset();
        lowCutL.reset(); lowCutR.reset();
        highCutL.reset(); highCutR.reset();
        stoneResL.reset(); stoneResR.reset();
    }

    void processStereo(float& l, float& r, const CathedralParams& p, float extraMixMod = 0.0f) noexcept {
        float wet = clampf(p.cathedralAmount + extraMixMod * 0.4f, 0.0f, 1.0f);
        if (wet <= 0.0005f && !p.infiniteSustain) return;

        float sr = static_cast<float>(sampleRate);

        lowCutL.setLowpass(clampf(p.lowCutHz, 20.0f, 500.0f), sampleRate);
        lowCutR.setLowpass(clampf(p.lowCutHz, 20.0f, 500.0f), sampleRate);
        float effHighCut = clampf(p.highCutHz * (1.0f - p.darkness * 0.65f), 450.0f, 16000.0f);
        highCutL.setLowpass(effHighCut, sampleRate);
        highCutR.setLowpass(effHighCut, sampleRate);

        float inL = highCutL.processLP(lowCutL.processHP(l));
        float inR = highCutR.processLP(lowCutR.processHP(r));

        preDelayL.push(inL);
        preDelayR.push(inR);
        float preSamp = clampf(p.preDelayMs * 0.001f * sr, 1.0f, sr * 0.28f);
        float pdL = preDelayL.readLinear(preSamp);
        float pdR = preDelayR.readLinear(preSamp);

        earlyLineL.push(pdL);
        earlyLineR.push(pdR);
        float erL = 0.0f, erR = 0.0f;
        static constexpr float kErMs[6] = { 14.3f, 27.1f, 41.7f, 63.2f, 88.5f, 121.4f };
        for (int i = 0; i < 6; ++i) {
            float d = kErMs[i] * (0.5f + p.size * 0.9f) * 0.001f * sr;
            float tapGain = (1.0f - i * 0.12f) * 0.25f;
            erL += earlyLineL.readLinear(d) * tapGain * (i % 2 == 0 ? 1.0f : -0.8f);
            erR += earlyLineR.readLinear(d * 1.07f) * tapGain * (i % 2 == 0 ? -0.8f : 1.0f);
        }
        if (p.convMix > 0.01f) {
            float cvL = 0.0f, cvR = 0.0f;
            for (size_t i = 0; i < irTaps.size(); ++i) {
                cvL += earlyLineL.readLinear(irTaps[i].delaySamples) * irTaps[i].gain;
                cvR += earlyLineR.readLinear(irTaps[i].delaySamples * 1.03f) * irTaps[i].gain;
            }
            erL = lerpf(erL, cvL, p.convMix * 0.65f);
            erR = lerpf(erR, cvR, p.convMix * 0.65f);
        }

        float diffGain = clampf(p.diffusion * 0.68f, 0.0f, 0.68f);
        float dInL = pdL, dInR = pdR;
        for (int i = 0; i < kNumDiffusers; ++i) {
            float delL = diffL[i].readLinear(diffSamples[i]);
            float vL = dInL - delL * diffGain;
            diffL[i].push(vL);
            dInL = delL + vL * diffGain;

            float delR = diffR[i].readLinear(diffSamples[i] * 1.04f);
            float vR = dInR - delR * diffGain;
            diffR[i].push(vR);
            dInR = delR + vR * diffGain;
        }

        float sizeScale = 0.55f + clampf(p.size, 0.0f, 1.0f) * 1.35f;
        float fb = p.infiniteSustain
                 ? 0.9965f
                 : (0.45f + clampf(p.reverbTime, 0.0f, 1.0f) * 0.532f);
        float inputFeed = p.infiniteSustain ? 0.12f : 0.42f;
        float dampHz = 9500.0f * std::pow(0.06f, clampf(p.damping * 0.8f + p.darkness * 0.35f, 0.0f, 1.0f));

        std::array<float, kNumFdnLines> x{};
        for (int i = 0; i < kNumFdnLines; ++i) {
            lfoPhases[i] += (0.09f + i * 0.037f) / sr;
            if (lfoPhases[i] >= 1.0f) lfoPhases[i] -= 1.0f;
            float modSamp = std::sin(kTwoPiF * lfoPhases[i]) * (6.0f + p.size * 14.0f);
            float raw = fdnLines[i].readLinear(baseFdnSamples[i] * sizeScale + modSamp);
            dampFilters[i].setLowpass(dampHz, sampleRate);
            x[i] = dampFilters[i].processLP(raw);
        }

        auto butterfly = [](float& a, float& b) noexcept {
            float s = a + b;
            float d = a - b;
            a = s;
            b = d;
        };
        std::array<float, kNumFdnLines> m = x;
        for (int i = 0; i < 8; i += 2) butterfly(m[i], m[i + 1]);
        for (int i = 0; i < 8; i += 4) { butterfly(m[i], m[i + 2]); butterfly(m[i + 1], m[i + 3]); }
        for (int i = 0; i < 4; ++i) butterfly(m[i], m[i + 4]);

        constexpr float kHadamardNorm = 0.35355339f;
        for (int i = 0; i < kNumFdnLines; ++i) {
            float src = (i % 2 == 0) ? dInL : dInR;
            float nextVal = m[i] * kHadamardNorm * fb + src * inputFeed;
            if (p.infiniteSustain) {
                nextVal = fastTanh(nextVal * 1.05f) * 0.96f;
            }
            fdnLines[i].push(nextVal);
        }

        float lateL = (x[0] + x[2] - x[4] + x[6]) * 0.35f;
        float lateR = (x[1] - x[3] + x[5] + x[7]) * 0.35f;

        if (p.lowFreqResonance > 0.01f) {
            stoneResL.setParams(Biquad::Type::Peak, 118.0f, 1.8f, p.lowFreqResonance * 6.5f, sampleRate);
            stoneResR.setParams(Biquad::Type::Peak, 112.0f, 1.8f, p.lowFreqResonance * 6.5f, sampleRate);
            lateL = stoneResL.process(lateL);
            lateR = stoneResR.process(lateR);
        }

        float wetL = erL * p.earlyReflections + lateL * p.lateReflections;
        float wetR = erR * p.earlyReflections + lateR * p.lateReflections;

        float mid = (wetL + wetR) * 0.5f;
        float side = (wetL - wetR) * 0.5f * clampf(p.width * 1.35f, 0.0f, 1.5f);
        wetL = mid + side;
        wetR = mid - side;

        float dryGain = (1.0f - wet * 0.65f) * (1.0f - p.distance * 0.55f);
        float wetGain = clampf(wet * 1.15f + (p.infiniteSustain ? 0.45f : 0.0f), 0.0f, 1.25f);

        l = l * dryGain + wetL * wetGain;
        r = r * dryGain + wetR * wetGain;
    }

private:
    struct IrTap { float delaySamples; float gain; };

    double sampleRate = 44100.0;
    DelayLine preDelayL, preDelayR;
    DelayLine earlyLineL, earlyLineR;
    std::array<DelayLine, kNumFdnLines> fdnLines;
    std::array<float, kNumFdnLines> baseFdnSamples{};
    std::array<float, kNumFdnLines> lfoPhases{};
    std::array<OnePole, kNumFdnLines> dampFilters;
    std::array<DelayLine, kNumDiffusers> diffL, diffR;
    std::array<float, kNumDiffusers> diffSamples{};
    std::vector<IrTap> irTaps;

    OnePole lowCutL, lowCutR, highCutL, highCutR;
    Biquad stoneResL, stoneResR;
};

} // namespace abyssal
