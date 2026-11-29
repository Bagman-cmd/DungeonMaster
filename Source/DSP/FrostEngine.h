#pragma once

#include "DSPCommon.h"
#include <array>
#include <cmath>

namespace abyssal {

struct FrostParams {
    float frostAmount = 0.25f;
    float iceResonance = 0.35f;
    float frozenWidth = 0.75f;
    float coldFilter = 0.50f;
    float frozenModulation = 0.30f;
    float airTexture = 0.25f;
    float frozenDelay = 0.35f;
    float crystalDensity = 0.40f;
    float temperature = 0.30f;
    float windAmount = 0.20f;
};

class FrostEngine {
public:
    static constexpr int kNumIceCombs = 4;

    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        double scale = sampleRate / 44100.0;

        static constexpr float kIceDelays[kNumIceCombs] = { 311.0f, 439.0f, 617.0f, 829.0f };
        for (int i = 0; i < kNumIceCombs; ++i) {
            combBase[i] = kIceDelays[i] * static_cast<float>(scale);
            combs[i].prepare(static_cast<int>(combBase[i] * 2.0f) + 32);
            combLp[i].reset();
            lfoPh[i] = static_cast<float>(i) * 0.23f;
        }
        frozenDelL.prepare(static_cast<int>(sampleRate * 0.85) + 32);
        frozenDelR.prepare(static_cast<int>(sampleRate * 0.85) + 32);
        pink.reset(0xF8057001u);
        reset();
    }

    void reset() noexcept {
        for (auto& c : combs) c.reset();
        for (auto& f : combLp) f.reset();
        frozenDelL.reset();
        frozenDelR.reset();
        coldNotchL.reset(); coldNotchR.reset();
        windBpL.reset(); windBpR.reset();
        airHpL.reset(); airHpR.reset();
        windLfo = 0.0f;
        ringPhase = 0.0f;
    }

    void processStereo(float& l, float& r, const FrostParams& p) noexcept {
        float amt = clampf(p.frostAmount, 0.0f, 1.0f);
        if (amt <= 0.0005f) return;

        float sr = static_cast<float>(sampleRate);
        float coldness = 1.0f - clampf(p.temperature, 0.0f, 1.0f);

        coldNotchL.setParams(Biquad::Type::Peak, 260.0f, 0.9f, -(p.coldFilter * (3.0f + coldness * 4.5f)) * amt, sampleRate);
        coldNotchR.setParams(Biquad::Type::Peak, 260.0f, 0.9f, -(p.coldFilter * (3.0f + coldness * 4.5f)) * amt, sampleRate);
        float cL = coldNotchL.process(l);
        float cR = coldNotchR.process(r);

        float iceFb = clampf(0.30f + p.iceResonance * 0.56f, 0.0f, 0.86f);
        float combL = 0.0f, combR = 0.0f;
        float monoIn = (cL + cR) * 0.5f;
        for (int i = 0; i < kNumIceCombs; ++i) {
            lfoPh[i] += (0.06f + i * 0.043f + p.frozenModulation * 0.25f) / sr;
            if (lfoPh[i] >= 1.0f) lfoPh[i] -= 1.0f;
            float mod = std::sin(kTwoPiF * lfoPh[i]) * (3.0f + p.frozenModulation * 16.0f);
            float rd = combs[i].readLinear(combBase[i] * (0.85f + coldness * 0.35f) + mod);
            combLp[i].setLowpass(2400.0f + p.crystalDensity * 3800.0f, sampleRate);
            float filt = combLp[i].processLP(rd);
            combs[i].push(monoIn * 0.35f + filt * iceFb);
            if (i % 2 == 0) combL += filt * 0.35f; else combR += filt * 0.35f;
        }

        ringPhase += (220.0f + p.crystalDensity * 440.0f) / sr;
        if (ringPhase >= 1.0f) ringPhase -= 1.0f;
        airHpL.setLowpass(1400.0f, sampleRate);
        airHpR.setLowpass(1400.0f, sampleRate);
        float crysL = airHpL.processHP(combL) * std::sin(kTwoPiF * ringPhase) * p.crystalDensity * 0.35f;
        float crysR = airHpR.processHP(combR) * std::cos(kTwoPiF * ringPhase) * p.crystalDensity * 0.35f;

        float fdTimeL = (0.28f + p.frozenDelay * 0.34f) * sr;
        float fdTimeR = (0.37f + p.frozenDelay * 0.39f) * sr;
        float fdL = frozenDelL.readLinear(fdTimeL);
        float fdR = frozenDelR.readLinear(fdTimeR);
        float fdFb = clampf(0.25f + p.frozenDelay * 0.55f, 0.0f, 0.80f);
        frozenDelL.push((cL * 0.4f + combL * 0.6f + crysL) + fdR * fdFb);
        frozenDelR.push((cR * 0.4f + combR * 0.6f + crysR) + fdL * fdFb);

        float windL = 0.0f, windR = 0.0f;
        if (p.windAmount > 0.005f || p.airTexture > 0.005f) {
            windLfo += 0.14f / sr;
            if (windLfo >= 1.0f) windLfo -= 1.0f;
            float gust = 0.45f + 0.55f * std::sin(kTwoPiF * windLfo + 0.7f * std::sin(kTwoPiF * windLfo * 0.31f));
            float wFreq = 260.0f + gust * (520.0f + coldness * 450.0f);
            windBpL.setParams(Biquad::Type::BandPass, wFreq, 3.2f, 0.0f, sampleRate);
            windBpR.setParams(Biquad::Type::BandPass, wFreq * 1.09f, 3.2f, 0.0f, sampleRate);
            float pn1 = pink.process();
            float pn2 = pink.process();
            windL = windBpL.process(pn1) * p.windAmount * gust * 0.32f + pn1 * p.airTexture * 0.045f;
            windR = windBpR.process(pn2) * p.windAmount * gust * 0.32f + pn2 * p.airTexture * 0.045f;
        }

        float fxL = combL * p.iceResonance + crysL + fdL * p.frozenDelay * 0.65f + windL;
        float fxR = combR * p.iceResonance + crysR + fdR * p.frozenDelay * 0.65f + windR;
        float mid = (fxL + fxR) * 0.5f;
        float side = (fxL - fxR) * 0.5f * (0.6f + p.frozenWidth * 1.1f);
        fxL = mid + side;
        fxR = mid - side;

        l = lerpf(l, cL + fxL * 0.75f, amt);
        r = lerpf(r, cR + fxR * 0.75f, amt);
    }

private:
    double sampleRate = 44100.0;
    std::array<DelayLine, kNumIceCombs> combs;
    std::array<float, kNumIceCombs> combBase{};
    std::array<float, kNumIceCombs> lfoPh{};
    std::array<OnePole, kNumIceCombs> combLp;
    DelayLine frozenDelL, frozenDelR;
    Biquad coldNotchL, coldNotchR, windBpL, windBpR;
    OnePole airHpL, airHpR;
    PinkNoise pink;
    float windLfo = 0.0f;
    float ringPhase = 0.0f;
};

} // namespace abyssal
