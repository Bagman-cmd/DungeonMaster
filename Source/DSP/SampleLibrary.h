#pragma once

#include "DSPCommon.h"
#include <array>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstring>

namespace abyssal {

struct SampleBuffer {
    std::vector<float> left;
    std::vector<float> right;
    double sampleRate = 44100.0;
    float rootMidiNote = 48.0f; // C3
    bool loop = true;
    std::string name;

    bool empty() const noexcept { return left.empty(); }
    int length() const noexcept { return static_cast<int>(left.size()); }
};

class SampleLibrary {
public:
    static constexpr int kNumSamples = 20;

    enum SampleId : int {
        MedievalBells = 0,
        ChurchOrgan,
        Harpsichord,
        AncientPiano,
        ChoirTextures,
        Wind,
        Thunder,
        Rain,
        Fire,
        StoneAmbience,
        MetallicImpacts,
        DistantDrones,
        CreakingDoors,
        DarkAtmosphericTextures,
        MedievalLute,
        AncientHarp,
        WoodenRecorder,
        Harmonium,
        DulcimerPsaltery,
        HurdyGurdy
    };

    SampleLibrary() { generateProceduralFallbacks(); }

    bool loadWavFromMemory(int slot, const void* data, size_t sizeBytes) {
        if (slot < 0 || slot >= kNumSamples || data == nullptr || sizeBytes < 44) return false;
        std::string mem(static_cast<const char*>(data), sizeBytes);
        std::istringstream f(mem, std::ios::binary);
        return loadWavStream(slot, f);
    }

    bool loadWavFile(int slot, const std::string& path) {
        if (slot < 0 || slot >= kNumSamples) return false;
        std::ifstream f(path, std::ios::binary);
        if (!f.is_open()) return false;
        return loadWavStream(slot, f);
    }

    void loadDirectory(const std::string& dirPath) {
        static const char* filenames[kNumSamples] = {
            "01_medieval_bells.wav", "02_church_organ.wav", "03_harpsichord.wav",
            "04_ancient_piano.wav", "05_choir_textures.wav", "06_wind.wav",
            "07_thunder.wav", "08_rain.wav", "09_fire.wav", "10_stone_ambience.wav",
            "11_metallic_impacts.wav", "12_distant_drones.wav", "13_creaking_doors.wav",
            "14_dark_atmospheric_textures.wav", "15_medieval_lute.wav", "16_ancient_harp.wav",
            "17_wooden_recorder.wav", "18_harmonium.wav", "19_dulcimer_psaltery.wav",
            "20_hurdy_gurdy.wav"
        };
        for (int i = 0; i < kNumSamples; ++i) {
            loadWavFile(i, dirPath + "/" + filenames[i]);
        }
    }

    const SampleBuffer& getSample(int slot) const noexcept {
        return samples[static_cast<size_t>(std::clamp(slot, 0, kNumSamples - 1))];
    }

    void readInterpolated(int slot, double pos, float& outL, float& outR) const noexcept {
        const auto& s = getSample(slot);
        int len = s.length();
        if (len <= 1) { outL = outR = 0.0f; return; }
        if (s.loop) {
            pos = std::fmod(pos, static_cast<double>(len));
            if (pos < 0.0) pos += static_cast<double>(len);
        } else if (pos >= len - 1 || pos < 0.0) {
            outL = outR = 0.0f;
            return;
        }
        int i0 = static_cast<int>(pos);
        int i1 = (i0 + 1 < len) ? (i0 + 1) : (s.loop ? 0 : i0);
        float frac = static_cast<float>(pos - std::floor(pos));
        outL = lerpf(s.left[static_cast<size_t>(i0)], s.left[static_cast<size_t>(i1)], frac);
        outR = lerpf(s.right[static_cast<size_t>(i0)], s.right[static_cast<size_t>(i1)], frac);
    }

private:
    std::array<SampleBuffer, kNumSamples> samples;

    static bool shouldLoopSlot(int slot) noexcept {
        return slot != MetallicImpacts && slot != Thunder && slot != CreakingDoors
            && slot != MedievalBells && slot != Harpsichord && slot != AncientPiano
            && slot != MedievalLute && slot != AncientHarp && slot != DulcimerPsaltery;
    }

    bool loadWavStream(int slot, std::istream& f) {
        char header[12]{};
        f.read(header, 12);
        if (std::memcmp(header, "RIFF", 4) != 0 || std::memcmp(header + 8, "WAVE", 4) != 0)
            return false;

        uint16_t numChannels = 1;
        uint32_t sr = 44100;
        uint16_t bitsPerSample = 16;
        std::vector<int16_t> rawPcm;

        while (f.good()) {
            char chunkId[4]{};
            uint32_t chunkSize = 0;
            f.read(chunkId, 4);
            f.read(reinterpret_cast<char*>(&chunkSize), 4);
            if (!f.good()) break;

            if (std::memcmp(chunkId, "fmt ", 4) == 0 && chunkSize >= 16) {
                uint16_t audioFmt = 0;
                f.read(reinterpret_cast<char*>(&audioFmt), 2);
                f.read(reinterpret_cast<char*>(&numChannels), 2);
                f.read(reinterpret_cast<char*>(&sr), 4);
                f.seekg(6, std::ios::cur);
                f.read(reinterpret_cast<char*>(&bitsPerSample), 2);
                if (chunkSize > 16) f.seekg(static_cast<std::streamoff>(chunkSize - 16), std::ios::cur);
            } else if (std::memcmp(chunkId, "data", 4) == 0 && bitsPerSample == 16) {
                rawPcm.resize(chunkSize / 2);
                f.read(reinterpret_cast<char*>(rawPcm.data()), static_cast<std::streamsize>(chunkSize));
                break;
            } else {
                f.seekg(static_cast<std::streamoff>(chunkSize), std::ios::cur);
            }
        }

        if (rawPcm.empty() || numChannels == 0) return false;

        size_t frames = rawPcm.size() / numChannels;
        SampleBuffer buf;
        buf.sampleRate = static_cast<double>(sr);
        buf.rootMidiNote = 48.0f;
        buf.loop = shouldLoopSlot(slot);
        buf.left.resize(frames);
        buf.right.resize(frames);
        constexpr float inv = 1.0f / 32768.0f;
        for (size_t i = 0; i < frames; ++i) {
            buf.left[i] = static_cast<float>(rawPcm[i * numChannels]) * inv;
            buf.right[i] = (numChannels > 1)
                ? static_cast<float>(rawPcm[i * numChannels + 1]) * inv
                : buf.left[i];
        }
        buf.name = samples[static_cast<size_t>(slot)].name;
        samples[static_cast<size_t>(slot)] = std::move(buf);
        return true;
    }

    void generateProceduralFallbacks() {
        static const char* names[kNumSamples] = {
            "Medieval Bells", "Church Organ", "Harpsichord", "Ancient Piano",
            "Choir Textures", "Wind", "Thunder", "Rain", "Fire", "Stone Ambience",
            "Metallic Impacts", "Distant Drones", "Creaking Doors", "Dark Atmospheric Textures",
            "Medieval Lute", "Ancient Harp", "Wooden Recorder", "Harmonium",
            "Dulcimer & Psaltery", "Hurdy-Gurdy"
        };
        constexpr int sr = 22050;
        constexpr int len = sr * 2;
        FastRng rng(0x6071C001u);

        for (int s = 0; s < kNumSamples; ++s) {
            auto& buf = samples[static_cast<size_t>(s)];
            buf.name = names[s];
            buf.sampleRate = static_cast<double>(sr);
            buf.rootMidiNote = 48.0f;
            buf.loop = shouldLoopSlot(s);
            buf.left.resize(len);
            buf.right.resize(len);
            OnePole lpL, lpR;
            lpL.setLowpass(1600.0f, sr);
            lpR.setLowpass(1550.0f, sr);

            for (int i = 0; i < len; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(sr);
                float f0 = 130.81f;
                float l = 0.0f, r = 0.0f;
                if (s == MedievalBells) {
                    float env = std::exp(-t * 1.4f);
                    l = env * (std::sin(kTwoPiF * f0 * t) + 0.7f * std::sin(kTwoPiF * f0 * 1.183f * t));
                    r = env * (std::sin(kTwoPiF * f0 * 1.002f * t) + 0.7f * std::sin(kTwoPiF * f0 * 1.185f * t));
                } else if (s == Harpsichord || s == AncientPiano || s == MedievalLute || s == AncientHarp || s == DulcimerPsaltery) {
                    float dec = (s == MedievalLute) ? 3.2f : (s == Harpsichord ? 2.6f : 1.5f);
                    float env = std::exp(-t * dec);
                    for (int h = 1; h <= 6; ++h) {
                        l += (env / h) * std::sin(kTwoPiF * f0 * h * t);
                        r += (env / h) * std::sin(kTwoPiF * f0 * 1.002f * h * t + 0.2f);
                    }
                } else if (s == ChurchOrgan || s == Harmonium || s == WoodenRecorder || s == HurdyGurdy) {
                    l = 0.5f * std::sin(kTwoPiF * f0 * t) + 0.35f * std::sin(kTwoPiF * f0 * 2.0f * t) + 0.2f * std::sin(kTwoPiF * f0 * 3.0f * t);
                    r = 0.5f * std::sin(kTwoPiF * f0 * 1.002f * t) + 0.35f * std::sin(kTwoPiF * f0 * 2.0f * t);
                } else {
                    float env = (s == MetallicImpacts || s == Thunder) ? std::exp(-t * 1.8f) : 1.0f;
                    l = lpL.processLP(rng.nextBipolar()) * env;
                    r = lpR.processLP(rng.nextBipolar()) * env;
                }
                buf.left[static_cast<size_t>(i)] = clampf(l * 0.6f, -1.0f, 1.0f);
                buf.right[static_cast<size_t>(i)] = clampf(r * 0.6f, -1.0f, 1.0f);
            }
        }
    }
};

} // namespace abyssal
