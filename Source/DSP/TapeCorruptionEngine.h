#pragma once

#include "DSPCommon.h"
#include <cmath>

namespace abyssal {

enum class TapeModel : int {
    OldCassette = 0,
    DamagedReel,
    ForgottenArchive
};

struct TapeCorruptionParams {
    float tapeAmount = 0.30f;
    int model = 0;
    float saturation = 0.35f;
    float wow = 0.25f;
    float flutter = 0.20f;
    float tapeSpeed = 1.0f;
    float tapeAge = 0.30f;
    float hiss = 0.20f;
    float crackle = 0.15f;
    float dropouts = 0.10f;
    float noiseFloor = 0.15f;
    float frequencyLoss = 0.30f;
    float headBump = 0.35f;
    float stereoInstability = 0.20f;
    float magneticDamage = 0.15f;
    bool tapeStop = false;
};

class TapeCorruptionEngine {
public:
    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        int maxDel = static_cast<int>(sampleRate * 0.25) + 32;
        delayL.prepare(maxDel);
        delayR.prepare(maxDel);
        pink.reset(0x7A9E001u);
        rng.seed(0x7A9E002u);
        reset();
    }

    void reset() noexcept {
        delayL.reset();
        delayR.reset();
        hfLossL.reset(); hfLossR.reset();
        hpL.reset(); hpR.reset();
        headBumpL.reset(); headBumpR.reset();
        wowPhase = 0.0f;
        flutterPhase = 0.0f;
        azPhase = 0.0f;
        tapeStopEnv = 1.0f;
        tapeStopDelay = 0.0f;
        dropEnvL = dropEnvR = 1.0f;
        dropTargetL = dropTargetR = 1.0f;
        dropCountL = dropCountR = 0;
    }

    void processStereo(float& l, float& r, const TapeCorruptionParams& p, float extraMod = 0.0f) noexcept {
        float amt = clampf(p.tapeAmount + extraMod * 0.4f, 0.0f, 1.0f);
        if (amt <= 0.0005f && !p.tapeStop) return;

        float sr = static_cast<float>(sampleRate);
        auto mdl = static_cast<TapeModel>(std::clamp(p.model, 0, 2));

        float modelCutHz = (mdl == TapeModel::OldCassette)      ? 5200.0f
                         : (mdl == TapeModel::DamagedReel)      ? 8800.0f
                                                                : 2600.0f;
        float modelBumpHz = (mdl == TapeModel::OldCassette)     ? 110.0f
                          : (mdl == TapeModel::DamagedReel)     ? 65.0f
                                                                : 145.0f;
        float modelHissMul = (mdl == TapeModel::OldCassette)    ? 1.25f
                           : (mdl == TapeModel::DamagedReel)    ? 0.80f
                                                                : 1.65f;
        float modelWowMul = (mdl == TapeModel::DamagedReel)     ? 1.45f
                          : (mdl == TapeModel::ForgottenArchive)? 1.75f
                                                                : 1.0f;

        float speedFactor = clampf(p.tapeSpeed, 0.25f, 1.5f);
        wowPhase += (0.48f * speedFactor) / sr;
        if (wowPhase >= 1.0f) wowPhase -= 1.0f;
        flutterPhase += (7.8f * speedFactor) / sr;
        if (flutterPhase >= 1.0f) flutterPhase -= 1.0f;
        azPhase += 0.21f / sr;
        if (azPhase >= 1.0f) azPhase -= 1.0f;

        float wowMod = std::sin(kTwoPiF * wowPhase + 0.5f * std::sin(kTwoPiF * wowPhase * 0.37f));
        float fltMod = std::sin(kTwoPiF * flutterPhase) * 0.65f + rng.nextBipolar() * 0.15f;

        float wowDepthMs = (p.wow * modelWowMul + p.tapeAge * 0.25f) * amt * 9.5f;
        float fltDepthMs = (p.flutter + p.tapeAge * 0.15f) * amt * 1.4f;
        float azOffsetMs = std::sin(kTwoPiF * azPhase) * p.stereoInstability * amt * 2.2f;

        float stopTarget = p.tapeStop ? 0.0f : 1.0f;
        tapeStopEnv += (stopTarget - tapeStopEnv) * (3.2f / sr);
        if (p.tapeStop) {
            tapeStopDelay = std::min(tapeStopDelay + (1.0f - tapeStopEnv), sr * 0.20f);
        } else {
            tapeStopDelay *= 0.9992f;
        }

        delayL.push(l);
        delayR.push(r);

        float baseDel = sr * 0.015f + tapeStopDelay;
        float delL = baseDel + (wowMod * wowDepthMs + fltMod * fltDepthMs) * 0.001f * sr;
        float delR = baseDel + (wowMod * wowDepthMs + fltMod * fltDepthMs + azOffsetMs) * 0.001f * sr;

        float tL = delayL.readLinear(delL);
        float tR = delayR.readLinear(delR);

        float effCut = modelCutHz * std::pow(0.18f, clampf(p.frequencyLoss * amt + p.tapeAge * 0.35f, 0.0f, 1.0f));
        effCut *= clampf(speedFactor, 0.35f, 1.25f);
        hfLossL.setLowpass(clampf(effCut, 320.0f, 16000.0f), sampleRate);
        hfLossR.setLowpass(clampf(effCut * (1.0f - p.stereoInstability * 0.18f), 320.0f, 16000.0f), sampleRate);
        hpL.setLowpass(mdl == TapeModel::ForgottenArchive ? 120.0f : 35.0f, sampleRate);
        hpR.setLowpass(mdl == TapeModel::ForgottenArchive ? 120.0f : 35.0f, sampleRate);

        tL = hpL.processHP(hfLossL.processLP(tL));
        tR = hpR.processHP(hfLossR.processLP(tR));

        if (p.headBump > 0.01f) {
            headBumpL.setParams(Biquad::Type::Peak, modelBumpHz, 1.2f, p.headBump * amt * 5.5f, sampleRate);
            headBumpR.setParams(Biquad::Type::Peak, modelBumpHz, 1.2f, p.headBump * amt * 5.5f, sampleRate);
            tL = headBumpL.process(tL);
            tR = headBumpR.process(tR);
        }

        float satDrive = 1.0f + (p.saturation * 2.8f + p.magneticDamage * 3.5f) * amt;
        float bias = p.magneticDamage * amt * 0.18f;
        tL = fastTanh((tL + bias) * satDrive) - fastTanh(bias * satDrive);
        tR = fastTanh((tR - bias * 0.7f) * satDrive) + fastTanh(bias * 0.7f * satDrive);

        float effDrop = clampf((p.dropouts + p.magneticDamage * 0.4f) * amt, 0.0f, 1.0f);
        if (dropCountL > 0) { if (--dropCountL == 0) dropTargetL = 1.0f; }
        else if (effDrop > 0.02f && rng.nextFloat() < effDrop * 2.5f / sr) {
            dropTargetL = 0.12f + rng.nextFloat() * 0.4f;
            dropCountL = static_cast<int>(sr * (0.02f + rng.nextFloat() * 0.12f));
        }
        if (dropCountR > 0) { if (--dropCountR == 0) dropTargetR = 1.0f; }
        else if (effDrop > 0.02f && rng.nextFloat() < effDrop * 2.5f / sr) {
            dropTargetR = 0.12f + rng.nextFloat() * 0.4f;
            dropCountR = static_cast<int>(sr * (0.02f + rng.nextFloat() * 0.12f));
        }
        dropEnvL += (dropTargetL - dropEnvL) * (65.0f / sr);
        dropEnvR += (dropTargetR - dropEnvR) * (65.0f / sr);
        tL *= dropEnvL;
        tR *= dropEnvR;

        float hissAmt = (p.hiss * 0.055f + p.noiseFloor * 0.035f) * modelHissMul * amt;
        if (hissAmt > 0.0002f) {
            tL += (pink.process() * 0.6f + rng.nextBipolar() * 0.4f) * hissAmt;
            tR += (pink.process() * 0.6f + rng.nextBipolar() * 0.4f) * hissAmt;
        }
        if (p.crackle > 0.01f && rng.nextFloat() < (p.crackle * amt * 35.0f / sr)) {
            float cr = rng.nextBipolar() * p.crackle * amt * 0.25f;
            tL += cr;
            tR += cr * 0.7f;
        }

        float stopGain = clampf(tapeStopEnv * 1.4f, 0.0f, 1.0f);
        l = lerpf(l, tL, amt) * stopGain;
        r = lerpf(r, tR, amt) * stopGain;
    }

private:
    double sampleRate = 44100.0;
    DelayLine delayL, delayR;
    OnePole hfLossL, hfLossR, hpL, hpR;
    Biquad headBumpL, headBumpR;
    PinkNoise pink;
    FastRng rng;

    float wowPhase = 0.0f;
    float flutterPhase = 0.0f;
    float azPhase = 0.0f;
    float tapeStopEnv = 1.0f;
    float tapeStopDelay = 0.0f;
    float dropEnvL = 1.0f, dropEnvR = 1.0f;
    float dropTargetL = 1.0f, dropTargetR = 1.0f;
    int dropCountL = 0, dropCountR = 0;
};

} // namespace abyssal
