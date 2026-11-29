#pragma once

#include "DSPCommon.h"
#include <array>
#include <cmath>

namespace abyssal {

struct EffectsParams {
    float distortionDrive = 0.10f;
    float saturation = 0.15f;

    float chorusMix = 0.15f;
    float chorusRate = 0.35f;
    float chorusDepth = 0.40f;

    float flangerMix = 0.0f;
    float flangerRate = 0.18f;
    float flangerFeedback = 0.45f;

    float phaserMix = 0.0f;
    float phaserRate = 0.12f;
    float phaserFeedback = 0.40f;

    float freqShiftMix = 0.0f;
    float freqShiftHz = 0.0f;

    float delayMix = 0.20f;
    float delayTimeSec = 0.42f;
    float delayFeedback = 0.42f;
    bool tapeEchoMode = true;

    float hallReverbMix = 0.20f;
    float hallSize = 0.60f;
    float hallDecay = 0.55f;

    float noiseGenLevel = 0.0f;
    float stereoWidth = 1.0f;

    float masterDarkness = 0.25f;
    float masterVolume = 0.80f;
};

class EffectsRack {
public:
    void prepare(double sr) {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        chorusDelL.prepare(static_cast<int>(sampleRate * 0.06) + 16);
        chorusDelR.prepare(static_cast<int>(sampleRate * 0.06) + 16);
        flangDelL.prepare(static_cast<int>(sampleRate * 0.03) + 16);
        flangDelR.prepare(static_cast<int>(sampleRate * 0.03) + 16);
        echoDelL.prepare(static_cast<int>(sampleRate * 1.8) + 32);
        echoDelR.prepare(static_cast<int>(sampleRate * 1.8) + 32);

        double sc = sampleRate / 44100.0;
        static constexpr int kHallLens[4] = { 1129, 1483, 1871, 2269 };
        for (int i = 0; i < 4; ++i) {
            hallBase[i] = static_cast<float>(kHallLens[i] * sc);
            hallLines[i].prepare(static_cast<int>(hallBase[i] * 1.8f) + 32);
        }
        pink.reset(0xEFEC7001u);
        reset();
    }

    void reset() noexcept {
        chorusDelL.reset(); chorusDelR.reset();
        flangDelL.reset(); flangDelR.reset();
        echoDelL.reset(); echoDelR.reset();
        for (auto& h : hallLines) h.reset();
        for (auto& d : hallDamp) d.reset();
        echoLpL.reset(); echoLpR.reset();
        darkLpL.reset(); darkLpR.reset();
        chorusPh = flangPh = phaserPh = shiftPh = echoWowPh = 0.0f;
        flangFbL = flangFbR = phaserFbL = phaserFbR = 0.0f;
        apStateL.fill(0.0f); apStateR.fill(0.0f);
        hilbL.fill(0.0f); hilbR.fill(0.0f);
        limEnv = 1.0f;
    }

    void processStereo(float& l, float& r, const EffectsParams& p,
                       float chorusMod = 0.0f, float noiseMod = 0.0f, float revMod = 0.0f) noexcept {
        float sr = static_cast<float>(sampleRate);

        if (p.distortionDrive > 0.01f) {
            float drv = 1.0f + p.distortionDrive * 7.5f;
            l = lerpf(l, fastTanh(l * drv), p.distortionDrive * 0.85f);
            r = lerpf(r, fastTanh(r * drv), p.distortionDrive * 0.85f);
        }
        if (p.saturation > 0.01f) {
            l = lerpf(l, tubeSaturate(l, p.saturation), p.saturation * 0.7f);
            r = lerpf(r, tubeSaturate(r, p.saturation), p.saturation * 0.7f);
        }

        if (p.freqShiftMix > 0.005f && std::fabs(p.freqShiftHz) > 0.05f) {
            shiftPh += p.freqShiftHz / sr;
            if (shiftPh >= 1.0f) shiftPh -= 1.0f;
            if (shiftPh < 0.0f) shiftPh += 1.0f;
            float c = std::cos(kTwoPiF * shiftPh);
            float s = std::sin(kTwoPiF * shiftPh);
            auto processHilbert = [](float x, std::array<float, 4>& st, float& outI, float& outQ) noexcept {
                float a1 = 0.402192f, a2 = 0.856171f;
                float b1 = 0.161758f, b2 = 0.733029f;
                float yI1 = a1 * (x - st[0]) + st[1]; st[1] = x; st[0] = yI1;
                float yQ1 = b1 * (x - st[2]) + st[3]; st[3] = x; st[2] = yQ1;
                outI = yI1 * a2 + x * (1.0f - a2);
                outQ = yQ1 * b2;
            };
            float iL, qL, iR, qR;
            processHilbert(l, hilbL, iL, qL);
            processHilbert(r, hilbR, iR, qR);
            l = lerpf(l, iL * c - qL * s, p.freqShiftMix);
            r = lerpf(r, iR * c - qR * s, p.freqShiftMix);
        }

        float effChorus = clampf(p.chorusMix + chorusMod * 0.4f, 0.0f, 1.0f);
        if (effChorus > 0.005f) {
            chorusPh += clampf(p.chorusRate, 0.02f, 8.0f) / sr;
            if (chorusPh >= 1.0f) chorusPh -= 1.0f;
            float lfoL = std::sin(kTwoPiF * chorusPh);
            float lfoR = std::cos(kTwoPiF * chorusPh);
            chorusDelL.push(l);
            chorusDelR.push(r);
            float dL = (12.0f + lfoL * (1.5f + p.chorusDepth * 9.5f)) * 0.001f * sr;
            float dR = (14.5f + lfoR * (1.5f + p.chorusDepth * 9.5f)) * 0.001f * sr;
            l = lerpf(l, (l + chorusDelL.readLinear(dL)) * 0.72f, effChorus);
            r = lerpf(r, (r + chorusDelR.readLinear(dR)) * 0.72f, effChorus);
        }

        if (p.flangerMix > 0.005f) {
            flangPh += clampf(p.flangerRate, 0.01f, 5.0f) / sr;
            if (flangPh >= 1.0f) flangPh -= 1.0f;
            float mod = 0.5f + 0.5f * std::sin(kTwoPiF * flangPh);
            float dL = (0.8f + mod * 7.2f) * 0.001f * sr;
            float dR = (1.1f + (1.0f - mod) * 7.2f) * 0.001f * sr;
            float fb = clampf(p.flangerFeedback, -0.88f, 0.88f);
            float outFL = flangDelL.readLinear(dL);
            float outFR = flangDelR.readLinear(dR);
            flangDelL.push(flushDenormal(l + outFL * fb));
            flangDelR.push(flushDenormal(r + outFR * fb));
            l = lerpf(l, (l + outFL) * 0.7f, p.flangerMix);
            r = lerpf(r, (r + outFR) * 0.7f, p.flangerMix);
        }

        if (p.phaserMix > 0.005f) {
            phaserPh += clampf(p.phaserRate, 0.01f, 4.0f) / sr;
            if (phaserPh >= 1.0f) phaserPh -= 1.0f;
            float sweep = 220.0f + (0.5f + 0.5f * std::sin(kTwoPiF * phaserPh)) * 1800.0f;
            float w = kPiF * sweep / sr;
            float a = (1.0f - w) / (1.0f + w);
            float xL = l + phaserFbL * clampf(p.phaserFeedback, 0.0f, 0.82f);
            float xR = r + phaserFbR * clampf(p.phaserFeedback, 0.0f, 0.82f);
            for (int st = 0; st < 4; ++st) {
                float yL = -a * xL + apStateL[st];
                apStateL[st] = flushDenormal(xL + a * yL);
                xL = yL;
                float yR = -a * xR + apStateR[st];
                apStateR[st] = flushDenormal(xR + a * yR);
                xR = yR;
            }
            phaserFbL = xL; phaserFbR = xR;
            l = lerpf(l, (l + xL) * 0.7f, p.phaserMix);
            r = lerpf(r, (r + xR) * 0.7f, p.phaserMix);
        }

        if (p.delayMix > 0.005f) {
            echoWowPh += 0.65f / sr;
            if (echoWowPh >= 1.0f) echoWowPh -= 1.0f;
            float wow = p.tapeEchoMode ? (std::sin(kTwoPiF * echoWowPh) * 0.0035f * sr) : 0.0f;
            float dSampL = clampf(p.delayTimeSec * sr + wow, 16.0f, sr * 1.7f);
            float dSampR = clampf(p.delayTimeSec * 1.18f * sr - wow, 16.0f, sr * 1.7f);
            float tapL = echoDelL.readLinear(dSampL);
            float tapR = echoDelR.readLinear(dSampR);
            float cut = p.tapeEchoMode ? 2200.0f : 4200.0f;
            echoLpL.setLowpass(cut, sampleRate);
            echoLpR.setLowpass(cut, sampleRate);
            float fb = clampf(p.delayFeedback, 0.0f, 0.90f);
            float fL = echoLpL.processLP(tapL);
            float fR = echoLpR.processLP(tapR);
            if (p.tapeEchoMode) {
                fL = fastTanh(fL * 1.25f);
                fR = fastTanh(fR * 1.25f);
            }
            echoDelL.push(l + fR * fb);
            echoDelR.push(r + fL * fb);
            l += fL * p.delayMix;
            r += fR * p.delayMix;
        }

        float effHall = clampf(p.hallReverbMix + revMod * 0.35f, 0.0f, 1.0f);
        if (effHall > 0.005f) {
            float sz = 0.65f + p.hallSize * 0.95f;
            float fb = 0.40f + clampf(p.hallDecay, 0.0f, 1.0f) * 0.52f;
            float h[4];
            for (int i = 0; i < 4; ++i) {
                hallDamp[i].setLowpass(2800.0f, sampleRate);
                h[i] = hallDamp[i].processLP(hallLines[i].readLinear(hallBase[i] * sz));
            }
            float m0 = (h[0] + h[1] + h[2] + h[3]) * 0.5f;
            float m1 = (h[0] - h[1] + h[2] - h[3]) * 0.5f;
            float m2 = (h[0] + h[1] - h[2] - h[3]) * 0.5f;
            float m3 = (h[0] - h[1] - h[2] + h[3]) * 0.5f;
            hallLines[0].push(l * 0.45f + m0 * fb);
            hallLines[1].push(r * 0.45f + m1 * fb);
            hallLines[2].push(l * 0.45f + m2 * fb);
            hallLines[3].push(r * 0.45f + m3 * fb);
            l = lerpf(l, l * 0.7f + (h[0] + h[2]) * 0.55f, effHall);
            r = lerpf(r, r * 0.7f + (h[1] + h[3]) * 0.55f, effHall);
        }

        float effNoise = clampf(p.noiseGenLevel + noiseMod * 0.3f, 0.0f, 1.0f);
        if (effNoise > 0.002f) {
            l += pink.process() * effNoise * 0.14f;
            r += pink.process() * effNoise * 0.14f;
        }

        if (p.masterDarkness > 0.01f) {
            float cut = 18000.0f * std::pow(0.065f, clampf(p.masterDarkness, 0.0f, 1.0f));
            darkLpL.setLowpass(cut, sampleRate);
            darkLpR.setLowpass(cut, sampleRate);
            l = darkLpL.processLP(l);
            r = darkLpR.processLP(r);
        }

        float mid = (l + r) * 0.5f;
        float side = (l - r) * 0.5f * clampf(p.stereoWidth, 0.0f, 2.0f);
        l = (mid + side) * p.masterVolume;
        r = (mid - side) * p.masterVolume;

        float peak = std::max(std::fabs(l), std::fabs(r));
        float targetGain = (peak > 0.92f) ? (0.92f / peak) : 1.0f;
        float coeff = (targetGain < limEnv) ? (1.0f - std::exp(-1.0f / (0.001f * sr)))
                                            : (1.0f - std::exp(-1.0f / (0.080f * sr)));
        limEnv += (targetGain - limEnv) * coeff;
        l = clampf(fastTanh(l * limEnv), -0.98f, 0.98f);
        r = clampf(fastTanh(r * limEnv), -0.98f, 0.98f);
    }

private:
    double sampleRate = 44100.0;
    DelayLine chorusDelL, chorusDelR, flangDelL, flangDelR, echoDelL, echoDelR;
    std::array<DelayLine, 4> hallLines;
    std::array<float, 4> hallBase{};
    std::array<OnePole, 4> hallDamp;
    OnePole echoLpL, echoLpR, darkLpL, darkLpR;
    PinkNoise pink;

    float chorusPh = 0.0f, flangPh = 0.0f, phaserPh = 0.0f, shiftPh = 0.0f, echoWowPh = 0.0f;
    float flangFbL = 0.0f, flangFbR = 0.0f, phaserFbL = 0.0f, phaserFbR = 0.0f;
    std::array<float, 4> apStateL{}, apStateR{};
    std::array<float, 4> hilbL{}, hilbR{};
    float limEnv = 1.0f;
};

} // namespace abyssal
