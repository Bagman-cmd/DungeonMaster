#pragma once

#include <cmath>
#include <cstdint>
#include <algorithm>
#include <array>
#include <vector>

namespace abyssal {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 6.28318530717958647692;
constexpr float kPiF = 3.14159265358979323846f;
constexpr float kTwoPiF = 6.28318530717958647692f;

inline float flushDenormal(float x) noexcept {
    return (std::fabs(x) < 1e-20f) ? 0.0f : x;
}

inline float clampf(float x, float lo, float hi) noexcept {
    return (x < lo) ? lo : ((x > hi) ? hi : x);
}

inline float lerpf(float a, float b, float t) noexcept {
    return a + (b - a) * t;
}

inline float midiToFreq(float midiNote) noexcept {
    return 440.0f * std::pow(2.0f, (midiNote - 69.0f) / 12.0f);
}

inline float fastTanh(float x) noexcept {
    if (x < -3.0f) return -1.0f;
    if (x > 3.0f) return 1.0f;
    float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

inline float softClip(float x, float drive = 1.0f) noexcept {
    return fastTanh(x * drive);
}

inline float hardClip(float x, float thresh = 1.0f) noexcept {
    return clampf(x, -thresh, thresh);
}

inline float tubeSaturate(float x, float drive) noexcept {
    float g = x * (1.0f + drive * 4.5f);
    if (g >= 0.0f) {
        return fastTanh(g * 1.15f) * 0.92f;
    }
    return fastTanh(g * 0.85f) * 0.98f;
}

inline float transistorDistort(float x, float drive) noexcept {
    float g = x * (1.0f + drive * 8.0f);
    float y = (g > 0.0f) ? (1.0f - std::exp(-g)) : -(1.0f - std::exp(g * 1.25f));
    return clampf(y, -1.0f, 1.0f);
}

class FastRng {
public:
    explicit FastRng(uint32_t seed = 0x1347DEADu) noexcept : state(seed ? seed : 0x1347DEADu) {}

    void seed(uint32_t s) noexcept { state = s ? s : 0x1347DEADu; }

    uint32_t nextU32() noexcept {
        uint32_t x = state;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state = x;
        return x;
    }

    float nextFloat() noexcept {
        return static_cast<float>(nextU32() >> 8) * (1.0f / 16777216.0f);
    }

    float nextBipolar() noexcept {
        return nextFloat() * 2.0f - 1.0f;
    }

private:
    uint32_t state;
};

class PinkNoise {
public:
    void reset(uint32_t seed = 0xA8155A1u) noexcept {
        rng.seed(seed);
        b0 = b1 = b2 = b3 = b4 = b5 = b6 = 0.0f;
    }

    float process() noexcept {
        float white = rng.nextBipolar();
        b0 = 0.99886f * b0 + white * 0.0555179f;
        b1 = 0.99332f * b1 + white * 0.0750759f;
        b2 = 0.96900f * b2 + white * 0.1538520f;
        b3 = 0.86650f * b3 + white * 0.3104856f;
        b4 = 0.55000f * b4 + white * 0.5329522f;
        b5 = -0.7616f * b5 - white * 0.0168980f;
        float pink = b0 + b1 + b2 + b3 + b4 + b5 + b6 + white * 0.5362f;
        b6 = white * 0.115926f;
        return pink * 0.11f;
    }

private:
    FastRng rng;
    float b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0;
};

class OnePole {
public:
    void reset() noexcept { z1 = 0.0f; }

    void setLowpass(float freqHz, double sampleRate) noexcept {
        float fc = clampf(freqHz, 5.0f, static_cast<float>(sampleRate) * 0.45f);
        b1 = std::exp(-kTwoPiF * fc / static_cast<float>(sampleRate));
        a0 = 1.0f - b1;
    }

    float processLP(float x) noexcept {
        z1 = flushDenormal(x * a0 + z1 * b1);
        return z1;
    }

    float processHP(float x) noexcept {
        return x - processLP(x);
    }

private:
    float a0 = 1.0f;
    float b1 = 0.0f;
    float z1 = 0.0f;
};

class Biquad {
public:
    enum class Type { LowPass, HighPass, BandPass, Notch, LowShelf, HighShelf, Peak };

    void reset() noexcept { z1 = z2 = 0.0f; }

    void setParams(Type type, float freqHz, float q, float gainDb, double sampleRate) noexcept {
        float sr = static_cast<float>(sampleRate);
        float fc = clampf(freqHz, 12.0f, sr * 0.46f);
        float Q = clampf(q, 0.1f, 20.0f);
        float w0 = kTwoPiF * fc / sr;
        float cosW = std::cos(w0);
        float sinW = std::sin(w0);
        float alpha = sinW / (2.0f * Q);
        float A = std::pow(10.0f, gainDb / 40.0f);

        float nb0 = 1, nb1 = 0, nb2 = 0, na0 = 1, na1 = 0, na2 = 0;

        switch (type) {
            case Type::LowPass:
                nb0 = (1.0f - cosW) * 0.5f;
                nb1 = 1.0f - cosW;
                nb2 = (1.0f - cosW) * 0.5f;
                na0 = 1.0f + alpha;
                na1 = -2.0f * cosW;
                na2 = 1.0f - alpha;
                break;
            case Type::HighPass:
                nb0 = (1.0f + cosW) * 0.5f;
                nb1 = -(1.0f + cosW);
                nb2 = (1.0f + cosW) * 0.5f;
                na0 = 1.0f + alpha;
                na1 = -2.0f * cosW;
                na2 = 1.0f - alpha;
                break;
            case Type::BandPass:
                nb0 = alpha;
                nb1 = 0.0f;
                nb2 = -alpha;
                na0 = 1.0f + alpha;
                na1 = -2.0f * cosW;
                na2 = 1.0f - alpha;
                break;
            case Type::Notch:
                nb0 = 1.0f;
                nb1 = -2.0f * cosW;
                nb2 = 1.0f;
                na0 = 1.0f + alpha;
                na1 = -2.0f * cosW;
                na2 = 1.0f - alpha;
                break;
            case Type::LowShelf: {
                float sq = 2.0f * std::sqrt(A) * alpha;
                nb0 = A * ((A + 1.0f) - (A - 1.0f) * cosW + sq);
                nb1 = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * cosW);
                nb2 = A * ((A + 1.0f) - (A - 1.0f) * cosW - sq);
                na0 = (A + 1.0f) + (A - 1.0f) * cosW + sq;
                na1 = -2.0f * ((A - 1.0f) + (A + 1.0f) * cosW);
                na2 = (A + 1.0f) + (A - 1.0f) * cosW - sq;
                break;
            }
            case Type::HighShelf: {
                float sq = 2.0f * std::sqrt(A) * alpha;
                nb0 = A * ((A + 1.0f) + (A - 1.0f) * cosW + sq);
                nb1 = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cosW);
                nb2 = A * ((A + 1.0f) + (A - 1.0f) * cosW - sq);
                na0 = (A + 1.0f) - (A - 1.0f) * cosW + sq;
                na1 = 2.0f * ((A - 1.0f) - (A + 1.0f) * cosW);
                na2 = (A + 1.0f) - (A - 1.0f) * cosW - sq;
                break;
            }
            case Type::Peak:
                nb0 = 1.0f + alpha * A;
                nb1 = -2.0f * cosW;
                nb2 = 1.0f - alpha * A;
                na0 = 1.0f + alpha / A;
                na1 = -2.0f * cosW;
                na2 = 1.0f - alpha / A;
                break;
        }

        float invA0 = 1.0f / (na0 + 1e-12f);
        b0 = nb0 * invA0;
        b1 = nb1 * invA0;
        b2 = nb2 * invA0;
        a1 = na1 * invA0;
        a2 = na2 * invA0;
    }

    float process(float x) noexcept {
        float y = b0 * x + z1;
        z1 = flushDenormal(b1 * x - a1 * y + z2);
        z2 = flushDenormal(b2 * x - a2 * y);
        return y;
    }

private:
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    float z1 = 0, z2 = 0;
};

class DelayLine {
public:
    void prepare(int maxDelaySamples) {
        size = 1;
        while (size < maxDelaySamples + 4) size <<= 1;
        mask = size - 1;
        buffer.assign(static_cast<size_t>(size), 0.0f);
        writePos = 0;
    }

    void reset() noexcept {
        std::fill(buffer.begin(), buffer.end(), 0.0f);
        writePos = 0;
    }

    void push(float sample) noexcept {
        buffer[static_cast<size_t>(writePos)] = flushDenormal(sample);
        writePos = (writePos + 1) & mask;
    }

    float readLinear(float delaySamples) const noexcept {
        if (buffer.empty()) return 0.0f;
        float d = clampf(delaySamples, 1.0f, static_cast<float>(size - 2));
        float readIdx = static_cast<float>(writePos) - d;
        while (readIdx < 0.0f) readIdx += static_cast<float>(size);
        int i0 = static_cast<int>(readIdx) & mask;
        int i1 = (i0 + 1) & mask;
        float frac = readIdx - std::floor(readIdx);
        return buffer[static_cast<size_t>(i0)] * (1.0f - frac) + buffer[static_cast<size_t>(i1)] * frac;
    }

    int getCapacity() const noexcept { return size; }

private:
    std::vector<float> buffer;
    int size = 0;
    int mask = 0;
    int writePos = 0;
};

} // namespace abyssal
