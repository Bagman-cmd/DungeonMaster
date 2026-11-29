#pragma once

#include "DSPCommon.h"
#include "WavetableBank.h"
#include "SampleLibrary.h"
#include <array>
#include <cmath>

namespace abyssal {

enum class OscEngineType : int {
    Analog = 0,
    Wavetable,
    Sample,
    FM,
    Additive,
    Noise,
    Granular,
    PluckedString, // Physical Karplus-Strong / Waveguide Lute, Harp, Psaltery, Dulcimer, Harpsichord, Hurdy-Gurdy
    MedievalWind   // Physical Pipe/Breath/Reed model: Recorder, Flute, Fife, Shawm, Bagpipe, Harmonium
};

enum class SynthMode : int {
    AncientAnalog = 0,
    HauntedDigital,
    MedievalTexture,
    DegradedTape,
    OldKeyboard    // Early-1990s primitive digital keyboard / cassette ROMpler (Lamentation vibe)
};

struct OscParams {
    int engineType = 0;
    int waveform = 2;
    int sampleIndex = 0;
    int octave = 0;
    int semitone = 0;
    float fineCents = 0.0f;
    float detune = 0.12f;
    float level = 0.7f;
    float phaseOffset = 0.0f;
    int unisonVoices = 1;
    float wtPosition = 0.0f; // Also PluckedString pluck-position / MedievalWind breath-brightness
    float subLevel = 0.0f;   // Also Sympathetic drone string level
    float noiseLevel = 0.0f;
    float pan = 0.0f;
};

class AbyssalOscillator {
public:
    static constexpr int kMaxUnison = 7;
    static constexpr int kStringBufSize = 4096;

    void prepare(double sr, uint32_t seed = 0x51A7001u) noexcept {
        sampleRate = sr > 1000.0 ? sr : 44100.0;
        rng.seed(seed);
        pink.reset(seed ^ 0x9E3779B9u);
        bodyRes1.reset();
        bodyRes2.reset();
        windFormant1.reset();
        windFormant2.reset();
        oldKbLp.reset();
        reset();
    }

    void reset(float initialPhase = 0.0f) noexcept {
        for (int i = 0; i < kMaxUnison; ++i) {
            phases[static_cast<size_t>(i)] = std::fmod(initialPhase + i * 0.137f, 1.0f);
            fmPhases[static_cast<size_t>(i)] = 0.0f;
            driftPhase[static_cast<size_t>(i)] = rng.nextFloat();
        }
        subPhase = initialPhase;
        samplePos = 0.0;
        for (int g = 0; g < kNumGrains; ++g) {
            grainPos[g] = rng.nextFloat() * 4000.0;
            grainEnvPhase[g] = static_cast<float>(g) / static_cast<float>(kNumGrains);
        }
        stringBuf.fill(0.0f);
        sympBuf.fill(0.0f);
        stringWriteIdx = 0;
        sympWriteIdx = 0;
        ksPrev = 0.0f;
        sympPrev = 0.0f;
        breathEnv = 1.0f;
        vibPhase = 0.0f;
        noteAgeSec = 0.0f;
    }

    void triggerNote(const OscParams& p, float midiNote, float velocity, uint32_t roundRobinCounter) noexcept {
        reset(0.0f);
        noteVelocity = clampf(velocity, 0.05f, 1.0f);
        // Round-robin micro variation per trigger
        rng.seed(0x9E3779B9u ^ (roundRobinCounter * 2654435761u) ^ static_cast<uint32_t>(midiNote * 131.0f));
        notePitchJitterCents = rng.nextBipolar() * 4.5f;

        // Excite Karplus-Strong plucked string waveguide
        float note = midiNote + static_cast<float>(p.octave * 12 + p.semitone) + (p.fineCents * 0.01f);
        float freq = clampf(midiToFreq(note), 24.0f, 3500.0f);
        int delayLen = std::clamp(static_cast<int>(std::round(static_cast<float>(sampleRate) / freq)), 8, kStringBufSize - 4);
        float pluckPos = clampf(0.10f + p.wtPosition * 0.38f, 0.08f, 0.48f);
        int combShift = std::max(1, static_cast<int>(delayLen * pluckPos));

        // Velocity-dependent brightness smoothing on initial pluck burst
        float velBright = 0.25f + noteVelocity * 0.72f;
        // Harpsichord/Dulcimer/Psaltery brighter pluck than Lute/Harp
        bool isBrightPluck = (p.waveform >= 6 && p.waveform <= 9);
        float excLp = clampf(velBright * (isBrightPluck ? 0.92f : 0.62f), 0.15f, 0.96f);

        std::array<float, kStringBufSize> tmp{};
        float lpState = 0.0f;
        for (int i = 0; i < delayLen; ++i) {
            float raw = rng.nextBipolar() * (0.45f + 0.55f * noteVelocity);
            lpState += (raw - lpState) * excLp;
            tmp[static_cast<size_t>(i)] = lpState;
        }
        for (int i = 0; i <= delayLen + 1; ++i) {
            int idx = i % delayLen;
            int j = (idx - combShift + delayLen) % delayLen;
            stringBuf[static_cast<size_t>(i)] = tmp[static_cast<size_t>(idx)] - 0.80f * tmp[static_cast<size_t>(j)];
        }
        stringWriteIdx = (delayLen + 2) % kStringBufSize;

        // Sympathetic string excitation (soft octave/fifth)
        int sympLen = std::clamp(delayLen * 2 / 3, 8, kStringBufSize - 8);
        for (int i = 0; i <= sympLen + 1; ++i) {
            sympBuf[static_cast<size_t>(i)] = tmp[static_cast<size_t>(i % delayLen)] * 0.22f;
        }
        sympWriteIdx = (sympLen + 2) % kStringBufSize;
        breathEnv = 1.0f;
    }

    void process(const OscParams& p,
                 float baseMidiNote,
                 float pitchModSemitones,
                 float wtMod,
                 float levelMod,
                 SynthMode synthMode,
                 const WavetableBank& wtBank,
                 const SampleLibrary& sampleLib,
                 float& outL,
                 float& outR) noexcept {
        float effLevel = clampf(p.level + levelMod, 0.0f, 1.5f);
        if (effLevel <= 0.0001f && p.subLevel <= 0.0001f && p.noiseLevel <= 0.0001f) {
            outL = outR = 0.0f;
            return;
        }

        float sr = static_cast<float>(sampleRate);
        noteAgeSec += 1.0f / sr;

        // OldKeyboard mode adds gentle per-note tuning imperfection
        float oldKbDetune = (synthMode == SynthMode::OldKeyboard) ? (notePitchJitterCents * 0.01f) : 0.0f;
        float note = baseMidiNote
                   + static_cast<float>(p.octave * 12 + p.semitone)
                   + (p.fineCents * 0.01f)
                   + oldKbDetune
                   + pitchModSemitones;
        float baseFreq = clampf(midiToFreq(note), 8.0f, sr * 0.42f);

        int uniCount = std::clamp(p.unisonVoices, 1, kMaxUnison);
        float wtPos = clampf(p.wtPosition + wtMod, 0.0f, 1.0f);

        float sumL = 0.0f;
        float sumR = 0.0f;

        auto eng = static_cast<OscEngineType>(std::clamp(p.engineType, 0, 8));

        float modeDriftAmt = (synthMode == SynthMode::AncientAnalog)   ? 0.0022f
                           : (synthMode == SynthMode::DegradedTape)    ? 0.0060f
                           : (synthMode == SynthMode::OldKeyboard)     ? 0.0028f
                           : (synthMode == SynthMode::MedievalTexture) ? 0.0015f : 0.0004f;

        if (eng == OscEngineType::PluckedString) {
            // Karplus-Strong Waveguide Plucked / Bowed-Wheel String Engine
            float effFreq = clampf(baseFreq, 24.0f, 3500.0f);
            float fDelay = clampf(sr / effFreq - 0.5f, 4.0f, static_cast<float>(kStringBufSize - 6));
            int dInt = static_cast<int>(fDelay);
            float dFrac = fDelay - static_cast<float>(dInt);

            // Instrument character by waveform index:
            // 0..1: Medieval Lute (short warm woody gut decay)
            // 2..3: Renaissance Lute / Mandolin (crisper, shorter)
            // 4..5: Medieval Harp / Small Harp (long warm open string)
            // 6..7: Psaltery / Dulcimer (metallic-wood bright sustain)
            // 8..9: Lyre / Harpsichord (crisp harpsichord-like ring)
            // 10..13: Hurdy-Gurdy (continuous rosin wheel re-excitation!)
            bool isHurdy = (p.waveform >= 10);
            float damp = (p.waveform <= 1) ? 0.9915f
                       : (p.waveform <= 3) ? 0.9935f
                       : (p.waveform <= 5) ? 0.9972f
                       : (p.waveform <= 7) ? 0.9964f
                       : (p.waveform <= 9) ? 0.9958f : 0.9920f;
            // Higher notes decay naturally faster like real acoustic strings
            damp = clampf(damp - (effFreq / 4000.0f) * 0.004f, 0.960f, 0.9985f);

            // Read fractional delay tap
            auto readRing = [&](const std::array<float, kStringBufSize>& buf, int wIdx, int di, float df) noexcept {
                int i0 = (wIdx - di + kStringBufSize) % kStringBufSize;
                int i1 = (wIdx - di - 1 + kStringBufSize) % kStringBufSize;
                return buf[static_cast<size_t>(i0)] * (1.0f - df) + buf[static_cast<size_t>(i1)] * df;
            };

            float s = readRing(stringBuf, stringWriteIdx, dInt, dFrac);
            float brightBlend = clampf(0.18f + noteVelocity * 0.30f + wtPos * 0.25f, 0.15f, 0.75f);
            float filt = (s * brightBlend + ksPrev * (1.0f - brightBlend)) * damp;
            ksPrev = s;

            if (isHurdy) {
                // Continuous bowed wheel excitation + slight rosin noise
                phases[0] += effFreq / sr;
                if (phases[0] >= 1.0f) phases[0] -= 1.0f;
                float bow = std::sin(kTwoPiF * phases[0]) * 0.045f + pink.process() * 0.015f;
                filt = fastTanh((filt + bow) * 1.15f);
            }

            stringBuf[static_cast<size_t>(stringWriteIdx)] = flushDenormal(filt);
            stringWriteIdx = (stringWriteIdx + 1) % kStringBufSize;

            // Sympathetic fifth/octave resonance string if subLevel > 0
            float sympOut = 0.0f;
            if (p.subLevel > 0.01f) {
                float sympDelay = clampf(fDelay * 0.6674f, 4.0f, static_cast<float>(kStringBufSize - 6));
                int sInt = static_cast<int>(sympDelay);
                float sFrac = sympDelay - static_cast<float>(sInt);
                float srVal = readRing(sympBuf, sympWriteIdx, sInt, sFrac);
                float sf = (srVal * 0.5f + sympPrev * 0.5f) * 0.9965f + s * 0.008f;
                sympPrev = srVal;
                sympBuf[static_cast<size_t>(sympWriteIdx)] = flushDenormal(sf);
                sympWriteIdx = (sympWriteIdx + 1) % kStringBufSize;
                sympOut = sf * p.subLevel * 0.7f;
            }

            // Wooden Body Resonance (2-band acoustic wood chamber)
            float bodyF1 = (p.waveform <= 3) ? 124.0f : (p.waveform <= 5 ? 145.0f : (p.waveform <= 7 ? 245.0f : 310.0f));
            float bodyF2 = (p.waveform <= 3) ? 268.0f : (p.waveform <= 5 ? 340.0f : (p.waveform <= 7 ? 640.0f : 860.0f));
            bodyRes1.setParams(Biquad::Type::Peak, bodyF1, 3.2f, 5.5f, sampleRate);
            bodyRes2.setParams(Biquad::Type::Peak, bodyF2, 3.8f, 4.0f, sampleRate);
            float woody = bodyRes2.process(bodyRes1.process(s + sympOut));

            // Natural stereo width via slight micro-comb decorrelation
            sumL = woody * 1.6f;
            sumR = (woody * 0.88f + ksPrev * 0.14f) * 1.6f;
        } else if (eng == OscEngineType::MedievalWind) {
            // Physical Pipe / Breath / Free-Reed Wind Engine
            // 0..1: Wooden Recorder, 2..3: Medieval Flute, 4..5: Ancient Fife,
            // 6..7: Medieval Shawm, 8..9: Bagpipe Drone, 10..13: Harmonium / Reed Organ
            breathEnv *= std::exp(-1.0f / (0.065f * sr));
            vibPhase += (4.3f + wtPos * 1.5f) / sr;
            if (vibPhase >= 1.0f) vibPhase -= 1.0f;
            float vibRamp = clampf((noteAgeSec - 0.15f) * 1.8f, 0.0f, 1.0f);
            float vibSemi = std::sin(kTwoPiF * vibPhase) * vibRamp * (0.08f + wtPos * 0.10f);
            // Gentle breath pitch scoop at attack
            float scoopSemi = -0.18f * breathEnv;
            float windFreq = clampf(midiToFreq(note + vibSemi + scoopSemi), 16.0f, sr * 0.42f);

            float inc = windFreq / sr;
            phases[0] += inc;
            if (phases[0] >= 1.0f) phases[0] -= 1.0f;
            float ph = phases[0] + p.phaseOffset;

            float tone = 0.0f;
            float air = pink.process();
            if (p.waveform <= 3) {
                // Wooden Recorder / Medieval Flute: soft fundamental + hollow 3rd + breath chiff
                tone = std::sin(kTwoPiF * ph) * 0.90f
                     + std::sin(kTwoPiF * ph * 2.0f) * 0.22f
                     + std::sin(kTwoPiF * ph * 3.0f) * (0.28f + wtPos * 0.18f)
                     + std::sin(kTwoPiF * ph * 5.0f) * 0.06f;
                windFormant1.setParams(Biquad::Type::BandPass, clampf(windFreq * 2.1f, 350.0f, 2800.0f), 1.8f, 0.0f, sampleRate);
                float chiff = windFormant1.process(air) * (0.15f + breathEnv * 0.95f) * (0.35f + wtPos * 0.4f);
                tone = tone * 0.65f + chiff;
            } else if (p.waveform <= 5) {
                // Ancient Fife: clear hollow pipe with crisp chiff
                tone = std::sin(kTwoPiF * ph) * 0.85f
                     + std::sin(kTwoPiF * ph * 2.0f) * 0.35f
                     + std::sin(kTwoPiF * ph * 3.0f) * 0.22f;
                tone += air * (0.08f + breathEnv * 0.45f);
            } else if (p.waveform <= 7) {
                // Medieval Shawm: double-reed nasal pulse + conical bore formants
                float p01 = ph - std::floor(ph);
                float reed = (p01 < 0.28f) ? 0.8f : -0.4f;
                for (int h = 1; h <= 10; ++h) {
                    tone += (1.0f / std::pow(static_cast<float>(h), 0.75f)) * std::sin(kTwoPiF * ph * h);
                }
                tone = tone * 0.32f + reed * 0.35f;
                windFormant1.setParams(Biquad::Type::Peak, 780.0f, 2.8f, 7.0f, sampleRate);
                windFormant2.setParams(Biquad::Type::Peak, 1520.0f, 3.2f, 5.0f, sampleRate);
                tone = windFormant2.process(windFormant1.process(tone)) + air * 0.08f;
            } else if (p.waveform <= 9) {
                // Bagpipe Drone: rich fifth + octave reed bourdon
                for (int h = 1; h <= 12; ++h) {
                    tone += (1.0f / static_cast<float>(h)) * std::sin(kTwoPiF * ph * h);
                }
                phases[1] += (inc * 1.498f);
                if (phases[1] >= 1.0f) phases[1] -= 1.0f;
                tone = tone * 0.42f + std::sin(kTwoPiF * phases[1]) * 0.28f + std::sin(kTwoPiF * phases[1] * 2.0f) * 0.14f;
                windFormant1.setParams(Biquad::Type::Peak, 620.0f, 2.2f, 5.0f, sampleRate);
                tone = windFormant1.process(tone);
            } else {
                // Harmonium / Reed Organ / Chamber Organ: trembling bellows free-reed stops
                float trem = 1.0f + 0.06f * std::sin(kTwoPiF * ph * 0.015f + vibPhase * kTwoPiF);
                tone = std::sin(kTwoPiF * ph) * 0.85f
                     + std::sin(kTwoPiF * ph * 2.0f) * 0.55f
                     + std::sin(kTwoPiF * ph * 3.0f) * 0.42f
                     + std::sin(kTwoPiF * ph * 4.0f) * (0.20f + wtPos * 0.25f)
                     + std::sin(kTwoPiF * ph * 5.0f) * 0.18f
                     + std::sin(kTwoPiF * ph * 6.0f) * 0.10f;
                windFormant1.setParams(Biquad::Type::Peak, 460.0f, 2.0f, 4.5f, sampleRate);
                tone = windFormant1.process(tone * 0.45f) * trem + air * 0.05f;
            }
            sumL = tone;
            sumR = tone * 0.96f;
        } else if (eng == OscEngineType::Sample) {
            const auto& sb = sampleLib.getSample(p.sampleIndex);
            double pitchRatio = std::pow(2.0, (static_cast<double>(note) - sb.rootMidiNote) / 12.0)
                              * (sb.sampleRate / sampleRate);
            sampleLib.readInterpolated(p.sampleIndex, samplePos, sumL, sumR);
            samplePos += pitchRatio;
            if (sb.loop && sb.length() > 0) {
                while (samplePos >= sb.length()) samplePos -= sb.length();
            }
        } else if (eng == OscEngineType::Granular) {
            const auto& sb = sampleLib.getSample(p.sampleIndex);
            int len = std::max(1, sb.length());
            double pitchRatio = std::pow(2.0, (static_cast<double>(note) - sb.rootMidiNote) / 12.0)
                              * (sb.sampleRate / sampleRate);
            float grainRate = (1.5f + wtPos * 14.0f) / sr;
            for (int g = 0; g < kNumGrains; ++g) {
                grainEnvPhase[g] += grainRate;
                if (grainEnvPhase[g] >= 1.0f) {
                    grainEnvPhase[g] -= 1.0f;
                    grainPos[g] = static_cast<double>(rng.nextFloat()) * static_cast<double>(len) * 0.85;
                }
                float win = 0.5f - 0.5f * std::cos(kTwoPiF * grainEnvPhase[g]);
                float gL = 0.0f, gR = 0.0f;
                sampleLib.readInterpolated(p.sampleIndex, grainPos[g], gL, gR);
                grainPos[g] += pitchRatio;
                float gPan = (g % 2 == 0) ? 0.65f : 0.35f;
                sumL += gL * win * gPan;
                sumR += gR * win * (1.0f - gPan);
            }
            sumL *= 0.7f;
            sumR *= 0.7f;
        } else if (eng == OscEngineType::Noise) {
            sumL = lerpf(pink.process(), rng.nextBipolar() * 0.5f, wtPos);
            sumR = lerpf(pink.process(), rng.nextBipolar() * 0.5f, wtPos);
        } else {
            float norm = 1.0f / std::sqrt(static_cast<float>(uniCount));
            for (int u = 0; u < uniCount; ++u) {
                float uFrac = (uniCount == 1) ? 0.0f
                            : (static_cast<float>(u) / static_cast<float>(uniCount - 1)) * 2.0f - 1.0f;
                float detuneSemi = uFrac * p.detune * 0.45f;
                driftPhase[static_cast<size_t>(u)] += (0.17f + u * 0.09f) / sr;
                if (driftPhase[static_cast<size_t>(u)] > 1.0f) driftPhase[static_cast<size_t>(u)] -= 1.0f;
                float drift = std::sin(kTwoPiF * driftPhase[static_cast<size_t>(u)]) * modeDriftAmt;

                float freq = baseFreq * std::pow(2.0f, detuneSemi / 12.0f) * (1.0f + drift);
                float inc = freq / sr;
                float ph = phases[static_cast<size_t>(u)] + inc;
                if (ph >= 1.0f) ph -= std::floor(ph);
                phases[static_cast<size_t>(u)] = ph;
                float readPh = ph + p.phaseOffset;

                float v = 0.0f;
                if (eng == OscEngineType::Analog) {
                    if (p.waveform == WavetableBank::Pulse) {
                        float pw = clampf(0.15f + wtPos * 0.7f, 0.1f, 0.9f);
                        float p01 = readPh - std::floor(readPh);
                        v = (p01 < pw) ? 0.85f : -0.85f;
                    } else {
                        v = wtBank.sample(p.waveform, readPh);
                    }
                    v = fastTanh(v * 1.15f);
                } else if (eng == OscEngineType::Wavetable) {
                    v = wtBank.sampleMorphed(p.waveform, wtPos, readPh);
                } else if (eng == OscEngineType::FM) {
                    float modRatio = (p.waveform % 4 == 0) ? 1.5f
                                   : (p.waveform % 4 == 1) ? 2.0f
                                   : (p.waveform % 4 == 2) ? 3.1415f : 0.5f;
                    float fmP = fmPhases[static_cast<size_t>(u)] + inc * modRatio;
                    if (fmP >= 1.0f) fmP -= std::floor(fmP);
                    fmPhases[static_cast<size_t>(u)] = fmP;
                    float modIndex = 0.3f + wtPos * 4.5f;
                    v = std::sin(kTwoPiF * readPh + std::sin(kTwoPiF * fmP) * modIndex);
                } else if (eng == OscEngineType::Additive) {
                    // Drawbar-style organ & medieval harmonic synthesis
                    float h1 = std::sin(kTwoPiF * readPh);
                    float h2 = std::sin(kTwoPiF * readPh * 2.0f) * (0.65f - 0.2f * wtPos);
                    float h3 = std::sin(kTwoPiF * readPh * 3.0f) * (0.25f + 0.45f * wtPos);
                    float h4 = std::sin(kTwoPiF * readPh * 4.0f) * (0.20f + 0.30f * wtPos);
                    float h5 = std::sin(kTwoPiF * readPh * 5.0f) * (0.10f + 0.35f * wtPos);
                    float h7 = std::sin(kTwoPiF * readPh * 7.0f) * (0.05f + 0.25f * wtPos);
                    v = (h1 + h2 + h3 + h4 + h5 + h7) * 0.48f;
                }

                if (synthMode == SynthMode::HauntedDigital) {
                    v = std::round(v * 256.0f) / 256.0f;
                } else if (synthMode == SynthMode::MedievalTexture) {
                    v = fastTanh(v * 1.18f) * 0.88f + 0.12f * std::sin(kTwoPiF * readPh * 3.0f);
                } else if (synthMode == SynthMode::OldKeyboard) {
                    // Inexpensive 1990s ROMpler DAC: gentle 11-bit grain without harsh clipping
                    v = std::round(v * 512.0f) / 512.0f;
                }

                float panSpread = uFrac * 0.65f;
                float panL = std::cos((panSpread + 1.0f) * 0.25f * kPiF);
                float panR = std::sin((panSpread + 1.0f) * 0.25f * kPiF);
                sumL += v * panL * norm;
                sumR += v * panR * norm;
            }
        }

        if (eng != OscEngineType::PluckedString && p.subLevel > 0.0001f) {
            subPhase += (baseFreq * 0.5f) / sr;
            if (subPhase >= 1.0f) subPhase -= std::floor(subPhase);
            float sub = fastTanh(std::sin(kTwoPiF * subPhase) * 1.35f) * p.subLevel;
            sumL += sub;
            sumR += sub;
        }

        if (p.noiseLevel > 0.0001f) {
            float ns = pink.process() * p.noiseLevel;
            sumL += ns;
            sumR += ns;
        }

        if (synthMode == SynthMode::OldKeyboard) {
            // Limited 1990s cheap keyboard upper bandwidth (~5.2 kHz warm rolloff)
            oldKbLp.setLowpass(5200.0f, sampleRate);
            sumL = oldKbLp.processLP(sumL);
            sumR = sumR * 0.25f + sumL * 0.75f;
        }

        float panAngle = (clampf(p.pan, -1.0f, 1.0f) + 1.0f) * 0.25f * kPiF;
        outL = sumL * effLevel * std::cos(panAngle) * 1.414f;
        outR = sumR * effLevel * std::sin(panAngle) * 1.414f;
    }

private:
    static constexpr int kNumGrains = 4;
    double sampleRate = 44100.0;
    std::array<float, kMaxUnison> phases{};
    std::array<float, kMaxUnison> fmPhases{};
    std::array<float, kMaxUnison> driftPhase{};
    float subPhase = 0.0f;
    double samplePos = 0.0;
    double grainPos[kNumGrains] = {0, 0, 0, 0};
    float grainEnvPhase[kNumGrains] = {0.0f, 0.25f, 0.5f, 0.75f};

    std::array<float, kStringBufSize> stringBuf{};
    std::array<float, kStringBufSize> sympBuf{};
    int stringWriteIdx = 0;
    int sympWriteIdx = 0;
    float ksPrev = 0.0f;
    float sympPrev = 0.0f;
    Biquad bodyRes1, bodyRes2, windFormant1, windFormant2;
    OnePole oldKbLp;
    float breathEnv = 1.0f;
    float vibPhase = 0.0f;
    float noteAgeSec = 0.0f;
    float noteVelocity = 0.8f;
    float notePitchJitterCents = 0.0f;

    FastRng rng;
    PinkNoise pink;
};

} // namespace abyssal
