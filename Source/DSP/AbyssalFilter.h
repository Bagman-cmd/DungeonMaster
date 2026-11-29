#pragma once

#include "DSPCommon.h"
#include <cmath>

namespace abyssal {

enum class FilterType : int {
    LowPass = 0,
    HighPass,
    BandPass,
    Notch,
    Ladder24,
    SVF_Dark
};

struct FilterParams {
    int type = 4;
    float cutoffHz = 1200.0f;
    float resonance = 0.22f;
    float drive = 0.20f;
    float envAmount = 0.35f;
    float keyTrack = 0.35f;
};

class AbyssalFilter {
public:
    void prepare(double sr) noexcept {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        reset();
    }

    void reset() noexcept {
        s1L = s2L = s3L = s4L = 0.0f;
        s1R = s2R = s3R = s4R = 0.0f;
        ic1L = ic2L = ic1R = ic2R = 0.0f;
    }

    void processStereo(float& inL, float& inR,
                       const FilterParams& p,
                       float envValue,
                       float modValue,
                       float midiNote) noexcept {
        float keySemi = (midiNote - 60.0f) * p.keyTrack;
        float envSemi = envValue * p.envAmount * 60.0f;
        float modSemi = modValue * 48.0f;
        float fc = p.cutoffHz * std::pow(2.0f, (keySemi + envSemi + modSemi) / 12.0f);
        fc = clampf(fc, 22.0f, static_cast<float>(sampleRate) * 0.42f);

        float drv = 1.0f + p.drive * 4.5f;
        float xL = fastTanh(inL * drv);
        float xR = fastTanh(inR * drv);

        auto ftype = static_cast<FilterType>(std::clamp(p.type, 0, 5));

        if (ftype == FilterType::Ladder24) {
            float g = clampf(1.0f - std::exp(-kTwoPiF * fc / static_cast<float>(sampleRate * 2.0)), 0.0005f, 0.85f);
            float k = clampf(p.resonance * 3.85f, 0.0f, 3.85f);

            for (int os = 0; os < 2; ++os) {
                float fbL = xL - k * s4L;
                s1L = flushDenormal(s1L + g * (fastTanh(fbL) - fastTanh(s1L)));
                s2L = flushDenormal(s2L + g * (fastTanh(s1L) - fastTanh(s2L)));
                s3L = flushDenormal(s3L + g * (fastTanh(s2L) - fastTanh(s3L)));
                s4L = flushDenormal(s4L + g * (fastTanh(s3L) - fastTanh(s4L)));

                float fbR = xR - k * s4R;
                s1R = flushDenormal(s1R + g * (fastTanh(fbR) - fastTanh(s1R)));
                s2R = flushDenormal(s2R + g * (fastTanh(s1R) - fastTanh(s2R)));
                s3R = flushDenormal(s3R + g * (fastTanh(s2R) - fastTanh(s3R)));
                s4R = flushDenormal(s4R + g * (fastTanh(s3R) - fastTanh(s4R)));
            }
            float comp = 1.0f + k * 0.28f;
            inL = s4L * comp;
            inR = s4R * comp;
        } else {
            float g = std::tan(kPiF * fc / static_cast<float>(sampleRate));
            float k = 2.0f - 1.92f * clampf(p.resonance, 0.0f, 0.98f);
            float a1 = 1.0f / (1.0f + g * (g + k));
            float a2 = g * a1;
            float a3 = g * a2;

            float v3L = xL - ic2L;
            float v1L = a1 * ic1L + a2 * v3L;
            float v2L = ic2L + a2 * ic1L + a3 * v3L;
            ic1L = flushDenormal(2.0f * v1L - ic1L);
            ic2L = flushDenormal(2.0f * v2L - ic2L);
            float lpL = v2L;
            float bpL = v1L;
            float hpL = xL - k * v1L - v2L;

            float v3R = xR - ic2R;
            float v1R = a1 * ic1R + a2 * v3R;
            float v2R = ic2R + a2 * ic1R + a3 * v3R;
            ic1R = flushDenormal(2.0f * v1R - ic1R);
            ic2R = flushDenormal(2.0f * v2R - ic2R);
            float lpR = v2R;
            float bpR = v1R;
            float hpR = xR - k * v1R - v2R;

            switch (ftype) {
                case FilterType::LowPass:
                    inL = lpL; inR = lpR; break;
                case FilterType::HighPass:
                    inL = hpL; inR = hpR; break;
                case FilterType::BandPass:
                    inL = bpL; inR = bpR; break;
                case FilterType::Notch:
                    inL = lpL + hpL; inR = lpR + hpR; break;
                case FilterType::SVF_Dark:
                default:
                    inL = fastTanh(lpL * 0.92f + bpL * 0.18f);
                    inR = fastTanh(lpR * 0.92f + bpR * 0.18f);
                    break;
            }
        }
    }

private:
    double sampleRate = 44100.0;
    float s1L = 0, s2L = 0, s3L = 0, s4L = 0;
    float s1R = 0, s2R = 0, s3R = 0, s4R = 0;
    float ic1L = 0, ic2L = 0, ic1R = 0, ic2R = 0;
};

} // namespace abyssal
