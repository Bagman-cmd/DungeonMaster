#pragma once

#include "DSPCommon.h"
#include <cmath>

namespace abyssal {

struct OldSchoolParams {
    float attackSharpness = 0.0f;   // 0..1 percussive key click & fast attack punch
    float upperHarmonics = 0.0f;    // 0..1 upper-mid presence & raw harmonic bite
    float keyboardDistortion = 0.0f;// 0..1 controlled rough keyboard distortion
    float pitchInstability = 0.0f;  // 0..1 unstable oscillator/cassette pitch wobble
    float analogSaturation = 0.0f;  // 0..1 rough analog saturation
    float cassetteCrunch = 0.0f;    // 0..1 compressed grainy cassette grit
    float transientEmphasis = 0.0f; // 0..1 transient snap booster
    float monoWidth = 1.0f;         // 0..1 (0 = pure mono vintage image, 1 = full stereo)
    float tremoloDepth = 0.0f;      // 0..1 strong primitive tremolo
    float organNasality = 0.0f;     // 0..1 nasal ~950 Hz midrange formant peak
};

class OldSchoolKeyboardDSP {
public:
    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        pitchDelayL.prepare(static_cast<int>(sampleRate * 0.05) + 16);
        pitchDelayR.prepare(static_cast<int>(sampleRate * 0.05) + 16);
        rng.seed(0xFA34AA7Eu);
        reset();
    }

    void reset() noexcept {
        pitchDelayL.reset();
        pitchDelayR.reset();
        nasalL.reset(); nasalR.reset();
        upperL.reset(); upperR.reset();
        cassetteLpL.reset(); cassetteLpR.reset();
        envFast = envSlow = compEnv = 0.0f;
        tremPhase = 0.0f;
        wobbleVal = wobbleTarget = 0.0f;
        sineWobblePh = 0.0f;
    }

    void processStereo(float& l, float& r, const OldSchoolParams& p) noexcept {
        bool inactive = (p.attackSharpness <= 0.001f && p.upperHarmonics <= 0.001f
                      && p.keyboardDistortion <= 0.001f && p.pitchInstability <= 0.001f
                      && p.analogSaturation <= 0.001f && p.cassetteCrunch <= 0.001f
                      && p.transientEmphasis <= 0.001f && p.tremoloDepth <= 0.001f
                      && p.organNasality <= 0.001f && p.monoWidth >= 0.995f);
        if (inactive) return;

        float sr = static_cast<float>(sampleRate);

        // 1. Transient Emphasis & Attack Sharpness (fast vs slow envelope differential)
        float sigAbs = 0.5f * (std::fabs(l) + std::fabs(r));
        float fastCoeff = (sigAbs > envFast) ? (1.0f - std::exp(-1.0f / (0.0015f * sr)))
                                             : (1.0f - std::exp(-1.0f / (0.028f * sr)));
        float slowCoeff = (sigAbs > envSlow) ? (1.0f - std::exp(-1.0f / (0.045f * sr)))
                                             : (1.0f - std::exp(-1.0f / (0.140f * sr)));
        envFast += (sigAbs - envFast) * fastCoeff;
        envSlow += (sigAbs - envSlow) * slowCoeff;

        float transientDiff = std::max(0.0f, envFast - envSlow);
        float transBoost = 1.0f + clampf(transientDiff * (p.transientEmphasis * 5.5f + p.attackSharpness * 7.5f), 0.0f, 1.85f);
        l *= transBoost;
        r *= transBoost;

        // Sharp percussive keyboard click harmonic burst on sudden note attack
        if (p.attackSharpness > 0.05f && transientDiff > 0.015f) {
            float click = rng.nextBipolar() * transientDiff * p.attackSharpness * 0.45f;
            l += click;
            r += click;
        }

        // 2. Pitch Instability (unstable 90s keyboard / cassette wobble)
        if (p.pitchInstability > 0.005f) {
            if (rng.nextFloat() < 12.0f / sr) wobbleTarget = rng.nextBipolar();
            wobbleVal += (wobbleTarget - wobbleVal) * (18.0f / sr);
            sineWobblePh += 3.1f / sr;
            if (sineWobblePh >= 1.0f) sineWobblePh -= 1.0f;
            float mod = (wobbleVal * 0.65f + std::sin(kTwoPiF * sineWobblePh) * 0.35f) * p.pitchInstability;
            pitchDelayL.push(l);
            pitchDelayR.push(r);
            float baseD = 0.008f * sr;
            float dL = baseD + mod * 0.0055f * sr;
            float dR = baseD + mod * 0.0052f * sr + 2.0f;
            l = pitchDelayL.readLinear(dL);
            r = pitchDelayR.readLinear(dR);
        }

        // 3. Organ Nasality (~920 Hz nasal formant) & Upper Harmonics (~2.7 kHz bite)
        if (p.organNasality > 0.01f) {
            nasalL.setParams(Biquad::Type::Peak, 920.0f, 2.4f, p.organNasality * 8.5f, sampleRate);
            nasalR.setParams(Biquad::Type::Peak, 920.0f, 2.4f, p.organNasality * 8.5f, sampleRate);
            l = nasalL.process(l);
            r = nasalR.process(r);
        }
        if (p.upperHarmonics > 0.01f) {
            upperL.setParams(Biquad::Type::Peak, 2650.0f, 1.3f, p.upperHarmonics * 6.5f, sampleRate);
            upperR.setParams(Biquad::Type::Peak, 2650.0f, 1.3f, p.upperHarmonics * 6.5f, sampleRate);
            l = upperL.process(l);
            r = upperR.process(r);
            // Odd-harmonic edge exciter
            float edge = p.upperHarmonics * 0.35f;
            l = lerpf(l, fastTanh(l * 2.2f) * 0.72f, edge);
            r = lerpf(r, fastTanh(r * 2.2f) * 0.72f, edge);
        }

        // 4. Analog Saturation & Controlled Keyboard Distortion (headroom-preserving gain staging)
        if (p.analogSaturation > 0.01f) {
            float drv = 1.0f + p.analogSaturation * 3.2f;
            float norm = 1.0f / std::sqrt(drv);
            l = lerpf(l, tubeSaturate(l * drv * 0.55f, p.analogSaturation) * norm * 1.45f, p.analogSaturation * 0.85f);
            r = lerpf(r, tubeSaturate(r * drv * 0.55f, p.analogSaturation) * norm * 1.45f, p.analogSaturation * 0.85f);
        }
        if (p.keyboardDistortion > 0.01f) {
            float drv = 1.0f + p.keyboardDistortion * 5.8f;
            float dL = transistorDistort(l * 0.45f, p.keyboardDistortion) * 0.92f;
            float dR = transistorDistort(r * 0.45f, p.keyboardDistortion) * 0.92f;
            float foldL = fastTanh(l * drv) * 0.75f;
            float foldR = fastTanh(r * drv) * 0.75f;
            l = lerpf(l, 0.5f * (dL + foldL), p.keyboardDistortion * 0.85f);
            r = lerpf(r, 0.5f * (dR + foldR), p.keyboardDistortion * 0.85f);
        }

        // 5. Cassette Crunch (vintage compression + narrow bandwidth + tape grit)
        if (p.cassetteCrunch > 0.01f) {
            float lvl = std::max(std::fabs(l), std::fabs(r));
            compEnv += (lvl - compEnv) * (1.0f - std::exp(-1.0f / (0.018f * sr)));
            float compGain = 1.0f / (1.0f + compEnv * p.cassetteCrunch * 3.8f);
            float makeup = 1.0f + p.cassetteCrunch * 0.65f;
            l = fastTanh(l * compGain * makeup * (1.0f + p.cassetteCrunch * 1.2f));
            r = fastTanh(r * compGain * makeup * (1.0f + p.cassetteCrunch * 1.2f));
            cassetteLpL.setLowpass(6200.0f - p.cassetteCrunch * 2600.0f, sampleRate);
            cassetteLpR.setLowpass(6200.0f - p.cassetteCrunch * 2600.0f, sampleRate);
            l = cassetteLpL.processLP(l) + rng.nextBipolar() * p.cassetteCrunch * 0.012f;
            r = cassetteLpR.processLP(r) + rng.nextBipolar() * p.cassetteCrunch * 0.012f;
        }

        // 6. Strong Primitive Tremolo
        if (p.tremoloDepth > 0.005f) {
            tremPhase += 5.4f / sr;
            if (tremPhase >= 1.0f) tremPhase -= 1.0f;
            float tri = (tremPhase < 0.5f) ? (tremPhase * 4.0f - 1.0f) : (3.0f - tremPhase * 4.0f);
            float modGain = 1.0f - p.tremoloDepth * 0.55f * (0.5f + 0.5f * tri);
            l *= modGain;
            r *= modGain;
        }

        // 7. Narrow Vintage Mono Width (0 = pure mono, 1 = unchanged stereo)
        if (p.monoWidth < 0.995f) {
            float mid = (l + r) * 0.5f;
            float side = (l - r) * 0.5f * clampf(p.monoWidth, 0.0f, 1.0f);
            l = mid + side;
            r = mid - side;
        }
    }

private:
    double sampleRate = 44100.0;
    DelayLine pitchDelayL, pitchDelayR;
    Biquad nasalL, nasalR, upperL, upperR;
    OnePole cassetteLpL, cassetteLpR;
    FastRng rng;

    float envFast = 0.0f, envSlow = 0.0f, compEnv = 0.0f;
    float tremPhase = 0.0f;
    float wobbleVal = 0.0f, wobbleTarget = 0.0f;
    float sineWobblePh = 0.0f;
};

} // namespace abyssal
