#pragma once

#include "DSPCommon.h"
#include <cmath>

namespace abyssal {

struct RuinsParams {
    float ruinsAmount = 0.25f;
    float mechanicalDamage = 0.15f;
    float tapeWear = 0.20f;
    float signalDecay = 0.10f;
    float pitchDrift = 0.15f;
    float volumeInstability = 0.10f;
    float frequencyLoss = 0.20f;
    float crackleAmount = 0.15f;
    float dustAmount = 0.15f;
    float staticNoise = 0.08f;
    float analogDamage = 0.20f;
    float digitalCorruption = 0.05f;

    float bitDepth = 16.0f;
    float sampleRateReduce = 0.0f;
    float clockInstability = 0.0f;
    float tubeDrive = 0.15f;
    float transistorDrive = 0.0f;
    float decayMacro = 0.0f;
};

class RuinsEngine {
public:
    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        int maxDriftSamples = static_cast<int>(sampleRate * 0.06) + 16;
        driftDelayL.prepare(maxDriftSamples);
        driftDelayR.prepare(maxDriftSamples);
        pink.reset(0xD0571347u);
        rng.seed(0x801A5001u);
        reset();
    }

    void reset() noexcept {
        driftDelayL.reset();
        driftDelayR.reset();
        lpL.reset(); lpR.reset();
        hpL.reset(); hpR.reset();
        driftVal = 0.0f; driftTarget = 0.0f;
        volDrift = 1.0f; volTarget = 1.0f;
        dropoutEnv = 1.0f; dropoutTarget = 1.0f;
        dropoutCounter = 0;
        srHoldCounter = 0.0f;
        heldL = heldR = 0.0f;
        mechPhase = 0.0f;
        voltageSag = 1.0f;
    }

    void processStereo(float& l, float& r, const RuinsParams& p, float extraDegradMod = 0.0f) noexcept {
        float macro = clampf(p.ruinsAmount + p.decayMacro * 0.75f + extraDegradMod * 0.5f, 0.0f, 1.0f);
        if (macro <= 0.0005f && p.digitalCorruption <= 0.0005f && p.bitDepth >= 15.95f && p.sampleRateReduce <= 0.001f) {
            return;
        }

        float sr = static_cast<float>(sampleRate);
        float effPitchDrift = clampf(p.pitchDrift * macro + p.decayMacro * 0.35f, 0.0f, 1.0f);
        float effVolInstab  = clampf(p.volumeInstability * macro + p.decayMacro * 0.25f, 0.0f, 1.0f);
        float effSignalDec  = clampf(p.signalDecay * macro + p.decayMacro * 0.30f, 0.0f, 1.0f);
        float effAnalog     = clampf(p.analogDamage * macro + p.decayMacro * 0.40f, 0.0f, 1.0f);
        float effDigital    = clampf(p.digitalCorruption * macro + p.decayMacro * 0.35f, 0.0f, 1.0f);
        float effFreqLoss   = clampf((p.frequencyLoss + p.tapeWear * 0.5f) * macro + p.decayMacro * 0.35f, 0.0f, 1.0f);

        if (rng.nextFloat() < 8.0f / sr) {
            driftTarget = rng.nextBipolar();
        }
        driftVal += (driftTarget - driftVal) * (12.0f / sr);
        driftDelayL.push(l);
        driftDelayR.push(r);
        float baseDelay = sr * 0.012f;
        float modMs = effPitchDrift * 0.010f * sr;
        float dL = baseDelay + driftVal * modMs;
        float dR = baseDelay + driftVal * modMs * 0.92f + 1.5f;
        l = lerpf(l, driftDelayL.readLinear(dL), clampf(effPitchDrift * 1.4f, 0.0f, 1.0f));
        r = lerpf(r, driftDelayR.readLinear(dR), clampf(effPitchDrift * 1.4f, 0.0f, 1.0f));

        float sigEnergy = (std::fabs(l) + std::fabs(r)) * 0.5f;
        float sagTarget = 1.0f - clampf(sigEnergy * effAnalog * 0.35f, 0.0f, 0.45f);
        voltageSag += (sagTarget - voltageSag) * (40.0f / sr);
        float tDrive = clampf(p.tubeDrive * macro + effAnalog * 0.6f, 0.0f, 1.0f);
        if (tDrive > 0.01f) {
            l = lerpf(l, tubeSaturate(l * voltageSag, tDrive), clampf(tDrive * 1.2f, 0.0f, 1.0f));
            r = lerpf(r, tubeSaturate(r * voltageSag, tDrive), clampf(tDrive * 1.2f, 0.0f, 1.0f));
        }
        float trDrive = clampf(p.transistorDrive + effAnalog * 0.45f, 0.0f, 1.0f);
        if (trDrive > 0.02f) {
            l = lerpf(l, transistorDistort(l, trDrive), trDrive * 0.65f);
            r = lerpf(r, transistorDistort(r, trDrive), trDrive * 0.65f);
        }

        float effSRRed = clampf(p.sampleRateReduce + effDigital * 0.85f, 0.0f, 0.98f);
        float effBits = clampf(p.bitDepth - effDigital * 11.5f, 1.5f, 16.0f);
        if (effSRRed > 0.01f || effBits < 15.8f) {
            float jitter = 1.0f + rng.nextBipolar() * clampf(p.clockInstability + effDigital * 0.4f, 0.0f, 0.7f);
            float step = (1.0f + effSRRed * effSRRed * 48.0f) * std::max(0.25f, jitter);
            srHoldCounter += 1.0f;
            if (srHoldCounter >= step) {
                srHoldCounter -= step;
                heldL = l;
                heldR = r;
                if (effBits < 15.8f) {
                    float levels = std::pow(2.0f, effBits);
                    heldL = std::round(heldL * levels) / levels;
                    heldR = std::round(heldR * levels) / levels;
                }
            }
            float digMix = clampf(effDigital * 1.3f + (p.bitDepth < 15.5f || p.sampleRateReduce > 0.01f ? 0.85f : 0.0f), 0.0f, 1.0f);
            l = lerpf(l, heldL, digMix);
            r = lerpf(r, heldR, digMix);
        }

        if (effFreqLoss > 0.01f) {
            float cutLP = 16000.0f * std::pow(0.055f, effFreqLoss);
            float cutHP = 25.0f + effFreqLoss * 260.0f;
            lpL.setLowpass(cutLP, sampleRate);
            lpR.setLowpass(cutLP * 0.96f, sampleRate);
            hpL.setLowpass(cutHP, sampleRate);
            hpR.setLowpass(cutHP, sampleRate);
            l = hpL.processHP(lpL.processLP(l));
            r = hpR.processHP(lpR.processLP(r));
        }

        if (rng.nextFloat() < (10.0f / sr)) {
            volTarget = 1.0f - rng.nextFloat() * effVolInstab * 0.55f;
        }
        volDrift += (volTarget - volDrift) * (25.0f / sr);

        if (dropoutCounter > 0) {
            --dropoutCounter;
            if (dropoutCounter == 0) dropoutTarget = 1.0f;
        } else if (effSignalDec > 0.02f && rng.nextFloat() < (effSignalDec * effSignalDec * 3.5f / sr)) {
            dropoutTarget = 0.05f + rng.nextFloat() * 0.35f;
            dropoutCounter = static_cast<int>(sr * (0.015f + rng.nextFloat() * 0.14f));
        }
        dropoutEnv += (dropoutTarget - dropoutEnv) * (90.0f / sr);

        float gainMod = volDrift * dropoutEnv;
        l *= gainMod;
        r *= gainMod;

        float noiseL = 0.0f, noiseR = 0.0f;
        float effDust = clampf(p.dustAmount * macro, 0.0f, 1.0f);
        float effStatic = clampf(p.staticNoise * macro, 0.0f, 1.0f);
        float effCrackle = clampf(p.crackleAmount * macro, 0.0f, 1.0f);
        float effMech = clampf(p.mechanicalDamage * macro, 0.0f, 1.0f);

        if (effDust > 0.005f || effStatic > 0.005f) {
            float pn = pink.process();
            noiseL += pn * effDust * 0.14f + rng.nextBipolar() * effStatic * 0.08f;
            noiseR += pink.process() * effDust * 0.14f + rng.nextBipolar() * effStatic * 0.08f;
        }

        if (effCrackle > 0.005f) {
            float prob = (4.0f + effCrackle * 55.0f) / sr;
            if (rng.nextFloat() < prob) {
                float pop = rng.nextBipolar() * (0.15f + rng.nextFloat() * 0.45f) * effCrackle;
                if (rng.nextFloat() < 0.5f) noiseL += pop; else noiseR += pop;
            }
        }

        if (effMech > 0.005f) {
            mechPhase += 1.65f / sr;
            if (mechPhase >= 1.0f) mechPhase -= 1.0f;
            float thump = (mechPhase < 0.015f) ? std::sin(kTwoPiF * 95.0f * mechPhase) * effMech * 0.12f : 0.0f;
            float hum = std::sin(kTwoPiF * 50.0f * mechPhase) * effMech * 0.03f;
            noiseL += thump + hum;
            noiseR += thump * 0.85f + hum;
        }

        l = softClip(l + noiseL, 1.0f);
        r = softClip(r + noiseR, 1.0f);
    }

private:
    double sampleRate = 44100.0;
    DelayLine driftDelayL, driftDelayR;
    OnePole lpL, lpR, hpL, hpR;
    PinkNoise pink;
    FastRng rng;

    float driftVal = 0.0f, driftTarget = 0.0f;
    float volDrift = 1.0f, volTarget = 1.0f;
    float dropoutEnv = 1.0f, dropoutTarget = 1.0f;
    int dropoutCounter = 0;
    float srHoldCounter = 0.0f;
    float heldL = 0.0f, heldR = 0.0f;
    float mechPhase = 0.0f;
    float voltageSag = 1.0f;
};

} // namespace abyssal
