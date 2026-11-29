#pragma once

#include "DSPCommon.h"
#include <array>
#include <cmath>

namespace abyssal {

class WavetableBank {
public:
    static constexpr int kTableSize = 2048;
    static constexpr int kNumTables = 14;

    enum Waveform : int {
        Sine = 0,
        Triangle,
        Saw,
        Square,
        Pulse,
        AncientSaw,
        HollowPipe,
        FuneralBell,
        HauntedChoir,
        MedievalOrgan,
        IronCathedral,
        SubAbyss,
        CorruptedTape,
        AbyssalDrone
    };

    WavetableBank() { buildAll(); }

    float sample(int tableIdx, float phase01) const noexcept {
        int idx = std::clamp(tableIdx, 0, kNumTables - 1);
        float p = phase01 - std::floor(phase01);
        float fIdx = p * static_cast<float>(kTableSize);
        int i0 = static_cast<int>(fIdx) & (kTableSize - 1);
        int i1 = (i0 + 1) & (kTableSize - 1);
        float frac = fIdx - std::floor(fIdx);
        const auto& tbl = tables[static_cast<size_t>(idx)];
        return tbl[static_cast<size_t>(i0)] * (1.0f - frac) + tbl[static_cast<size_t>(i1)] * frac;
    }

    float sampleMorphed(int baseTable, float wtPos01, float phase01) const noexcept {
        float pos = clampf(wtPos01, 0.0f, 1.0f) * static_cast<float>(kNumTables - 1);
        int tA = std::clamp(baseTable, 0, kNumTables - 1);
        int tB = std::clamp(static_cast<int>(pos), 0, kNumTables - 1);
        float mix = clampf(wtPos01, 0.0f, 1.0f);
        if (mix < 0.001f) return sample(tA, phase01);
        float sA = sample(tA, phase01);
        float sB = sample(tB, phase01);
        int tC = std::min(tB + 1, kNumTables - 1);
        float fracB = pos - std::floor(pos);
        float sMorph = lerpf(sB, sample(tC, phase01), fracB);
        return lerpf(sA, sMorph, mix);
    }

private:
    std::array<std::array<float, kTableSize>, kNumTables> tables{};

    void normalizeTable(std::array<float, kTableSize>& tbl) {
        float peak = 0.0f;
        for (float v : tbl) peak = std::max(peak, std::fabs(v));
        if (peak > 1e-6f) {
            float inv = 0.95f / peak;
            for (float& v : tbl) v *= inv;
        }
    }

    void buildAll() {
        for (int i = 0; i < kTableSize; ++i) {
            double ph = static_cast<double>(i) / static_cast<double>(kTableSize);
            double w = kTwoPi * ph;

            tables[Sine][i] = static_cast<float>(std::sin(w));

            double tri = 0.0;
            for (int h = 1; h <= 21; h += 2) {
                double sign = (((h - 1) / 2) % 2 == 0) ? 1.0 : -1.0;
                tri += sign * std::sin(w * h) / (h * h);
            }
            tables[Triangle][i] = static_cast<float>(tri);

            double saw = 0.0;
            for (int h = 1; h <= 36; ++h) {
                double roll = std::cos((h - 1) * kPi / 74.0);
                saw += (roll / h) * std::sin(w * h);
            }
            tables[Saw][i] = static_cast<float>(saw);

            double sq = 0.0;
            for (int h = 1; h <= 35; h += 2) {
                double roll = std::cos((h - 1) * kPi / 74.0);
                sq += (roll / h) * std::sin(w * h);
            }
            tables[Square][i] = static_cast<float>(sq);

            double pls = 0.0;
            for (int h = 1; h <= 32; ++h) {
                pls += (std::sin(h * kPi * 0.25) / h) * std::cos(w * h);
            }
            tables[Pulse][i] = static_cast<float>(pls);

            double asaw = 0.0;
            for (int h = 1; h <= 24; ++h) {
                double weight = (h == 1 ? 1.2 : (h == 2 ? 0.65 : (h == 3 ? 0.55 : 0.7 / std::pow(h, 1.35))));
                asaw += weight * std::sin(w * h + 0.12 * h);
            }
            tables[AncientSaw][i] = static_cast<float>(asaw);

            double pipe = std::sin(w)
                        + 0.14 * std::sin(w * 2.0 + 0.3)
                        + 0.42 * std::sin(w * 3.0)
                        + 0.08 * std::sin(w * 4.0)
                        + 0.19 * std::sin(w * 5.0)
                        + 0.09 * std::sin(w * 7.0);
            tables[HollowPipe][i] = static_cast<float>(pipe);

            double bell = 0.85 * std::sin(w)
                        + 0.55 * std::sin(w * 2.0 + 0.5)
                        + 0.48 * std::sin(w * 3.0 + 1.1)
                        + 0.35 * std::sin(w * 5.0 + 0.7)
                        + 0.28 * std::sin(w * 7.0 + 1.9)
                        + 0.18 * std::sin(w * 11.0 + 0.4)
                        + 0.12 * std::sin(w * 13.0);
            tables[FuneralBell][i] = static_cast<float>(bell);

            double choir = 0.0;
            for (int h = 1; h <= 20; ++h) {
                double f1 = std::exp(-std::pow((h - 2.5) / 1.4, 2.0));
                double f2 = 0.65 * std::exp(-std::pow((h - 6.0) / 1.8, 2.0));
                double f3 = 0.25 * std::exp(-std::pow((h - 13.0) / 2.2, 2.0));
                choir += (f1 + f2 + f3) * std::sin(w * h + 0.2 * h);
            }
            tables[HauntedChoir][i] = static_cast<float>(choir);

            double org = 0.90 * std::sin(w)
                       + 0.72 * std::sin(w * 2.0)
                       + 0.45 * std::sin(w * 3.0)
                       + 0.52 * std::sin(w * 4.0)
                       + 0.26 * std::sin(w * 6.0)
                       + 0.22 * std::sin(w * 8.0)
                       + 0.10 * std::sin(w * 12.0);
            tables[MedievalOrgan][i] = static_cast<float>(org);

            double iron = std::sin(w + 1.35 * std::sin(w * 2.0) + 0.55 * std::sin(w * 3.0));
            tables[IronCathedral][i] = static_cast<float>(iron);

            double sub = std::sin(w) + 0.35 * std::sin(w * 2.0 - 0.4) + 0.22 * std::sin(w * 3.0);
            tables[SubAbyss][i] = static_cast<float>(std::tanh(sub * 1.4));

            double tape = std::sin(w + 0.4 * std::sin(w)) + 0.45 * std::sin(w * 2.0 + 0.9) - 0.25 * std::cos(w * 3.0);
            tables[CorruptedTape][i] = static_cast<float>(std::tanh(tape * 1.7));

            double drone = 0.0;
            const int har[] = {1, 2, 3, 4, 5, 7, 9, 12, 15};
            const double amp[] = {1.0, 0.7, 0.6, 0.35, 0.4, 0.25, 0.2, 0.12, 0.08};
            for (int k = 0; k < 9; ++k) {
                drone += amp[k] * std::sin(w * har[k] + k * 0.73);
            }
            tables[AbyssalDrone][i] = static_cast<float>(drone);
        }

        for (auto& tbl : tables) normalizeTable(tbl);
    }
};

} // namespace abyssal
