#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "../DSP/AbyssalSynth.h"
#include <array>
#include <string>
#include <vector>

namespace abyssal {

namespace ParamIDs {
    // Global
    inline constexpr const char* playMode        = "playMode";
    inline constexpr const char* synthMode       = "synthMode";
    inline constexpr const char* glideTime       = "glideTime";
    inline constexpr const char* velocitySens    = "velocitySens";
    inline constexpr const char* masterVolume    = "masterVolume";

    // Filter
    inline constexpr const char* filterType      = "filterType";
    inline constexpr const char* filterCutoff    = "filterCutoff";
    inline constexpr const char* filterRes       = "filterRes";
    inline constexpr const char* filterDrive     = "filterDrive";
    inline constexpr const char* filterEnvAmt    = "filterEnvAmt";
    inline constexpr const char* filterKeyTrack  = "filterKeyTrack";

    // Envelopes
    inline constexpr const char* ampAttack       = "ampAttack";
    inline constexpr const char* ampDecay        = "ampDecay";
    inline constexpr const char* ampSustain      = "ampSustain";
    inline constexpr const char* ampRelease      = "ampRelease";

    inline constexpr const char* fltAttack       = "fltAttack";
    inline constexpr const char* fltDecay        = "fltDecay";
    inline constexpr const char* fltSustain      = "fltSustain";
    inline constexpr const char* fltRelease      = "fltRelease";

    inline constexpr const char* pitAttack       = "pitAttack";
    inline constexpr const char* pitDecay        = "pitDecay";
    inline constexpr const char* pitSustain      = "pitSustain";
    inline constexpr const char* pitRelease      = "pitRelease";
    inline constexpr const char* pitEnvAmt       = "pitEnvAmt";

    // LFOs
    inline constexpr const char* lfo1Shape       = "lfo1Shape";
    inline constexpr const char* lfo1Rate        = "lfo1Rate";
    inline constexpr const char* lfo1Depth       = "lfo1Depth";
    inline constexpr const char* lfo2Shape       = "lfo2Shape";
    inline constexpr const char* lfo2Rate        = "lfo2Rate";
    inline constexpr const char* lfo2Depth       = "lfo2Depth";

    // 10 Dungeon Synth Macros
    inline constexpr const char* macroDarkness   = "macroDarkness";
    inline constexpr const char* macroDecay      = "macroDecay";
    inline constexpr const char* macroRuins      = "macroRuins";
    inline constexpr const char* macroFrost      = "macroFrost";
    inline constexpr const char* macroDepth      = "macroDepth";
    inline constexpr const char* macroAncient    = "macroAncient";
    inline constexpr const char* macroDrone      = "macroDrone";
    inline constexpr const char* macroInstab     = "macroInstab";
    inline constexpr const char* macroDust       = "macroDust";
    inline constexpr const char* macroVoid       = "macroVoid";

    // 5 Master Atmosphere Macros
    inline constexpr const char* masterRuins     = "masterRuins";
    inline constexpr const char* masterCathedral = "masterCathedral";
    inline constexpr const char* masterTape      = "masterTape";
    inline constexpr const char* masterFrost     = "masterFrost";
    inline constexpr const char* masterForgotten = "masterForgotten";

    // Ruins & Degradation Engine
    inline constexpr const char* ruinsAmount     = "ruinsAmount";
    inline constexpr const char* ruinsMech       = "ruinsMech";
    inline constexpr const char* ruinsTapeWear   = "ruinsTapeWear";
    inline constexpr const char* ruinsSigDecay   = "ruinsSigDecay";
    inline constexpr const char* ruinsPitchDrift = "ruinsPitchDrift";
    inline constexpr const char* ruinsVolInstab  = "ruinsVolInstab";
    inline constexpr const char* ruinsFreqLoss   = "ruinsFreqLoss";
    inline constexpr const char* ruinsCrackle    = "ruinsCrackle";
    inline constexpr const char* ruinsDust       = "ruinsDust";
    inline constexpr const char* ruinsStatic     = "ruinsStatic";
    inline constexpr const char* ruinsAnalogDmg  = "ruinsAnalogDmg";
    inline constexpr const char* ruinsDigital    = "ruinsDigital";
    inline constexpr const char* degBitDepth     = "degBitDepth";
    inline constexpr const char* degSRReduce     = "degSRReduce";
    inline constexpr const char* degClockInstab  = "degClockInstab";
    inline constexpr const char* degTubeDrive    = "degTubeDrive";
    inline constexpr const char* degTransDrive   = "degTransDrive";

    // Cathedral Engine
    inline constexpr const char* cathAmount      = "cathAmount";
    inline constexpr const char* cathSize        = "cathSize";
    inline constexpr const char* cathTime        = "cathTime";
    inline constexpr const char* cathEarly       = "cathEarly";
    inline constexpr const char* cathLate        = "cathLate";
    inline constexpr const char* cathDiffusion   = "cathDiffusion";
    inline constexpr const char* cathDamping     = "cathDamping";
    inline constexpr const char* cathPreDelay    = "cathPreDelay";
    inline constexpr const char* cathWidth       = "cathWidth";
    inline constexpr const char* cathDistance    = "cathDistance";
    inline constexpr const char* cathDarkness    = "cathDarkness";
    inline constexpr const char* cathLowRes      = "cathLowRes";
    inline constexpr const char* cathLowCut      = "cathLowCut";
    inline constexpr const char* cathHighCut     = "cathHighCut";
    inline constexpr const char* cathInfinite    = "cathInfinite";
    inline constexpr const char* cathConvMix     = "cathConvMix";
    inline constexpr const char* cathIR          = "cathIR";

    // Tape Corruption Engine
    inline constexpr const char* tapeAmount      = "tapeAmount";
    inline constexpr const char* tapeModel       = "tapeModel";
    inline constexpr const char* tapeSat         = "tapeSat";
    inline constexpr const char* tapeWow         = "tapeWow";
    inline constexpr const char* tapeFlutter     = "tapeFlutter";
    inline constexpr const char* tapeSpeed       = "tapeSpeed";
    inline constexpr const char* tapeAge         = "tapeAge";
    inline constexpr const char* tapeHiss        = "tapeHiss";
    inline constexpr const char* tapeCrackle     = "tapeCrackle";
    inline constexpr const char* tapeDropouts    = "tapeDropouts";
    inline constexpr const char* tapeNoiseFloor  = "tapeNoiseFloor";
    inline constexpr const char* tapeFreqLoss    = "tapeFreqLoss";
    inline constexpr const char* tapeHeadBump    = "tapeHeadBump";
    inline constexpr const char* tapeStereoInstab= "tapeStereoInstab";
    inline constexpr const char* tapeMagDmg      = "tapeMagDmg";
    inline constexpr const char* tapeStop        = "tapeStop";

    // Frost Engine
    inline constexpr const char* frostAmount     = "frostAmount";
    inline constexpr const char* frostIceRes     = "frostIceRes";
    inline constexpr const char* frostWidth      = "frostWidth";
    inline constexpr const char* frostColdFlt    = "frostColdFlt";
    inline constexpr const char* frostMod        = "frostMod";
    inline constexpr const char* frostAir        = "frostAir";
    inline constexpr const char* frostDelay      = "frostDelay";
    inline constexpr const char* frostCrystal    = "frostCrystal";
    inline constexpr const char* frostTemp       = "frostTemp";
    inline constexpr const char* frostWind       = "frostWind";

    // Effects Rack
    inline constexpr const char* fxDist          = "fxDist";
    inline constexpr const char* fxSat           = "fxSat";
    inline constexpr const char* fxChorusMix     = "fxChorusMix";
    inline constexpr const char* fxChorusRate    = "fxChorusRate";
    inline constexpr const char* fxChorusDepth   = "fxChorusDepth";
    inline constexpr const char* fxFlangerMix    = "fxFlangerMix";
    inline constexpr const char* fxFlangerRate   = "fxFlangerRate";
    inline constexpr const char* fxFlangerFb     = "fxFlangerFb";
    inline constexpr const char* fxPhaserMix     = "fxPhaserMix";
    inline constexpr const char* fxPhaserRate    = "fxPhaserRate";
    inline constexpr const char* fxPhaserFb      = "fxPhaserFb";
    inline constexpr const char* fxShiftMix      = "fxShiftMix";
    inline constexpr const char* fxShiftHz       = "fxShiftHz";
    inline constexpr const char* fxDelayMix      = "fxDelayMix";
    inline constexpr const char* fxDelayTime     = "fxDelayTime";
    inline constexpr const char* fxDelayFb       = "fxDelayFb";
    inline constexpr const char* fxTapeEcho      = "fxTapeEcho";
    inline constexpr const char* fxHallMix       = "fxHallMix";
    inline constexpr const char* fxHallSize      = "fxHallSize";
    inline constexpr const char* fxHallDecay     = "fxHallDecay";
    inline constexpr const char* fxNoiseGen      = "fxNoiseGen";
    inline constexpr const char* fxStereoWidth   = "fxStereoWidth";
    inline constexpr const char* fxDarkness      = "fxDarkness";

    // Old-School Aggressive Keyboard DSP (Bank V - Lamentation / Faerhaaven)
    inline constexpr const char* osAttackSharp   = "osAttackSharp";
    inline constexpr const char* osUpperHarm     = "osUpperHarm";
    inline constexpr const char* osKeyDist       = "osKeyDist";
    inline constexpr const char* osPitchInstab   = "osPitchInstab";
    inline constexpr const char* osAnalogSat     = "osAnalogSat";
    inline constexpr const char* osCassetteCrunch = "osCassetteCrunch";
    inline constexpr const char* osTransEmph     = "osTransEmph";
    inline constexpr const char* osMonoWidth     = "osMonoWidth";
    inline constexpr const char* osTremDepth     = "osTremDepth";
    inline constexpr const char* osOrganNasal    = "osOrganNasal";

    inline juce::String oscParam(int oscIdx, const char* suffix) {
        return "osc" + juce::String(oscIdx + 1) + "_" + suffix;
    }

    inline juce::String modParam(int slotIdx, const char* suffix) {
        return "mod" + juce::String(slotIdx + 1) + "_" + suffix;
    }
} // namespace ParamIDs

struct ParameterCache {
    // Holds raw float* atomic pointers into APVTS for lock-free audio thread reads
    std::atomic<float>* playMode = nullptr;
    std::atomic<float>* synthMode = nullptr;
    std::atomic<float>* glideTime = nullptr;
    std::atomic<float>* velocitySens = nullptr;
    std::atomic<float>* masterVolume = nullptr;

    struct OscPtrs {
        std::atomic<float>* engine = nullptr;
        std::atomic<float>* wave = nullptr;
        std::atomic<float>* sample = nullptr;
        std::atomic<float>* oct = nullptr;
        std::atomic<float>* semi = nullptr;
        std::atomic<float>* fine = nullptr;
        std::atomic<float>* detune = nullptr;
        std::atomic<float>* level = nullptr;
        std::atomic<float>* phase = nullptr;
        std::atomic<float>* unison = nullptr;
        std::atomic<float>* wtPos = nullptr;
        std::atomic<float>* sub = nullptr;
        std::atomic<float>* noise = nullptr;
        std::atomic<float>* pan = nullptr;
    };
    std::array<OscPtrs, 3> osc{};

    std::atomic<float>* filterType = nullptr;
    std::atomic<float>* filterCutoff = nullptr;
    std::atomic<float>* filterRes = nullptr;
    std::atomic<float>* filterDrive = nullptr;
    std::atomic<float>* filterEnvAmt = nullptr;
    std::atomic<float>* filterKeyTrack = nullptr;

    std::atomic<float>* ampA = nullptr; std::atomic<float>* ampD = nullptr; std::atomic<float>* ampS = nullptr; std::atomic<float>* ampR = nullptr;
    std::atomic<float>* fltA = nullptr; std::atomic<float>* fltD = nullptr; std::atomic<float>* fltS = nullptr; std::atomic<float>* fltR = nullptr;
    std::atomic<float>* pitA = nullptr; std::atomic<float>* pitD = nullptr; std::atomic<float>* pitS = nullptr; std::atomic<float>* pitR = nullptr;
    std::atomic<float>* pitEnvAmt = nullptr;

    std::atomic<float>* lfo1Shape = nullptr; std::atomic<float>* lfo1Rate = nullptr; std::atomic<float>* lfo1Depth = nullptr;
    std::atomic<float>* lfo2Shape = nullptr; std::atomic<float>* lfo2Rate = nullptr; std::atomic<float>* lfo2Depth = nullptr;

    struct ModPtrs {
        std::atomic<float>* src = nullptr;
        std::atomic<float>* dst = nullptr;
        std::atomic<float>* amt = nullptr;
    };
    std::array<ModPtrs, ModulationMatrix::kNumSlots> mod{};

    std::atomic<float>* macroDarkness = nullptr; std::atomic<float>* macroDecay = nullptr;
    std::atomic<float>* macroRuins = nullptr;    std::atomic<float>* macroFrost = nullptr;
    std::atomic<float>* macroDepth = nullptr;    std::atomic<float>* macroAncient = nullptr;
    std::atomic<float>* macroDrone = nullptr;    std::atomic<float>* macroInstab = nullptr;
    std::atomic<float>* macroDust = nullptr;     std::atomic<float>* macroVoid = nullptr;

    std::atomic<float>* masterRuins = nullptr;   std::atomic<float>* masterCathedral = nullptr;
    std::atomic<float>* masterTape = nullptr;    std::atomic<float>* masterFrost = nullptr;
    std::atomic<float>* masterForgotten = nullptr;

    std::atomic<float>* ruinsAmount = nullptr;   std::atomic<float>* ruinsMech = nullptr;
    std::atomic<float>* ruinsTapeWear = nullptr; std::atomic<float>* ruinsSigDecay = nullptr;
    std::atomic<float>* ruinsPitchDrift = nullptr; std::atomic<float>* ruinsVolInstab = nullptr;
    std::atomic<float>* ruinsFreqLoss = nullptr; std::atomic<float>* ruinsCrackle = nullptr;
    std::atomic<float>* ruinsDust = nullptr;     std::atomic<float>* ruinsStatic = nullptr;
    std::atomic<float>* ruinsAnalogDmg = nullptr;std::atomic<float>* ruinsDigital = nullptr;
    std::atomic<float>* degBitDepth = nullptr;   std::atomic<float>* degSRReduce = nullptr;
    std::atomic<float>* degClockInstab = nullptr;std::atomic<float>* degTubeDrive = nullptr;
    std::atomic<float>* degTransDrive = nullptr;

    std::atomic<float>* cathAmount = nullptr;    std::atomic<float>* cathSize = nullptr;
    std::atomic<float>* cathTime = nullptr;      std::atomic<float>* cathEarly = nullptr;
    std::atomic<float>* cathLate = nullptr;      std::atomic<float>* cathDiffusion = nullptr;
    std::atomic<float>* cathDamping = nullptr;   std::atomic<float>* cathPreDelay = nullptr;
    std::atomic<float>* cathWidth = nullptr;     std::atomic<float>* cathDistance = nullptr;
    std::atomic<float>* cathDarkness = nullptr;  std::atomic<float>* cathLowRes = nullptr;
    std::atomic<float>* cathLowCut = nullptr;    std::atomic<float>* cathHighCut = nullptr;
    std::atomic<float>* cathInfinite = nullptr;  std::atomic<float>* cathConvMix = nullptr;
    std::atomic<float>* cathIR = nullptr;

    std::atomic<float>* tapeAmount = nullptr;    std::atomic<float>* tapeModel = nullptr;
    std::atomic<float>* tapeSat = nullptr;       std::atomic<float>* tapeWow = nullptr;
    std::atomic<float>* tapeFlutter = nullptr;   std::atomic<float>* tapeSpeed = nullptr;
    std::atomic<float>* tapeAge = nullptr;       std::atomic<float>* tapeHiss = nullptr;
    std::atomic<float>* tapeCrackle = nullptr;   std::atomic<float>* tapeDropouts = nullptr;
    std::atomic<float>* tapeNoiseFloor = nullptr;std::atomic<float>* tapeFreqLoss = nullptr;
    std::atomic<float>* tapeHeadBump = nullptr;  std::atomic<float>* tapeStereoInstab = nullptr;
    std::atomic<float>* tapeMagDmg = nullptr;    std::atomic<float>* tapeStop = nullptr;

    std::atomic<float>* frostAmount = nullptr;   std::atomic<float>* frostIceRes = nullptr;
    std::atomic<float>* frostWidth = nullptr;    std::atomic<float>* frostColdFlt = nullptr;
    std::atomic<float>* frostMod = nullptr;      std::atomic<float>* frostAir = nullptr;
    std::atomic<float>* frostDelay = nullptr;    std::atomic<float>* frostCrystal = nullptr;
    std::atomic<float>* frostTemp = nullptr;     std::atomic<float>* frostWind = nullptr;

    std::atomic<float>* fxDist = nullptr;        std::atomic<float>* fxSat = nullptr;
    std::atomic<float>* fxChorusMix = nullptr;   std::atomic<float>* fxChorusRate = nullptr;
    std::atomic<float>* fxChorusDepth = nullptr; std::atomic<float>* fxFlangerMix = nullptr;
    std::atomic<float>* fxFlangerRate = nullptr; std::atomic<float>* fxFlangerFb = nullptr;
    std::atomic<float>* fxPhaserMix = nullptr;   std::atomic<float>* fxPhaserRate = nullptr;
    std::atomic<float>* fxPhaserFb = nullptr;    std::atomic<float>* fxShiftMix = nullptr;
    std::atomic<float>* fxShiftHz = nullptr;     std::atomic<float>* fxDelayMix = nullptr;
    std::atomic<float>* fxDelayTime = nullptr;   std::atomic<float>* fxDelayFb = nullptr;
    std::atomic<float>* fxTapeEcho = nullptr;    std::atomic<float>* fxHallMix = nullptr;
    std::atomic<float>* fxHallSize = nullptr;    std::atomic<float>* fxHallDecay = nullptr;
    std::atomic<float>* fxNoiseGen = nullptr;    std::atomic<float>* fxStereoWidth = nullptr;
    std::atomic<float>* fxDarkness = nullptr;

    std::atomic<float>* osAttackSharp = nullptr;   std::atomic<float>* osUpperHarm = nullptr;
    std::atomic<float>* osKeyDist = nullptr;       std::atomic<float>* osPitchInstab = nullptr;
    std::atomic<float>* osAnalogSat = nullptr;     std::atomic<float>* osCassetteCrunch = nullptr;
    std::atomic<float>* osTransEmph = nullptr;     std::atomic<float>* osMonoWidth = nullptr;
    std::atomic<float>* osTremDepth = nullptr;     std::atomic<float>* osOrganNasal = nullptr;

    void bind(juce::AudioProcessorValueTreeState& apvts) {
        auto g = [&apvts](const juce::String& id) { return apvts.getRawParameterValue(id); };
        playMode = g(ParamIDs::playMode); synthMode = g(ParamIDs::synthMode);
        glideTime = g(ParamIDs::glideTime); velocitySens = g(ParamIDs::velocitySens);
        masterVolume = g(ParamIDs::masterVolume);

        for (int i = 0; i < 3; ++i) {
            osc[i].engine = g(ParamIDs::oscParam(i, "engine"));
            osc[i].wave   = g(ParamIDs::oscParam(i, "wave"));
            osc[i].sample = g(ParamIDs::oscParam(i, "sample"));
            osc[i].oct    = g(ParamIDs::oscParam(i, "oct"));
            osc[i].semi   = g(ParamIDs::oscParam(i, "semi"));
            osc[i].fine   = g(ParamIDs::oscParam(i, "fine"));
            osc[i].detune = g(ParamIDs::oscParam(i, "detune"));
            osc[i].level  = g(ParamIDs::oscParam(i, "level"));
            osc[i].phase  = g(ParamIDs::oscParam(i, "phase"));
            osc[i].unison = g(ParamIDs::oscParam(i, "unison"));
            osc[i].wtPos  = g(ParamIDs::oscParam(i, "wtPos"));
            osc[i].sub    = g(ParamIDs::oscParam(i, "sub"));
            osc[i].noise  = g(ParamIDs::oscParam(i, "noise"));
            osc[i].pan    = g(ParamIDs::oscParam(i, "pan"));
        }

        filterType = g(ParamIDs::filterType); filterCutoff = g(ParamIDs::filterCutoff);
        filterRes = g(ParamIDs::filterRes); filterDrive = g(ParamIDs::filterDrive);
        filterEnvAmt = g(ParamIDs::filterEnvAmt); filterKeyTrack = g(ParamIDs::filterKeyTrack);

        ampA = g(ParamIDs::ampAttack); ampD = g(ParamIDs::ampDecay); ampS = g(ParamIDs::ampSustain); ampR = g(ParamIDs::ampRelease);
        fltA = g(ParamIDs::fltAttack); fltD = g(ParamIDs::fltDecay); fltS = g(ParamIDs::fltSustain); fltR = g(ParamIDs::fltRelease);
        pitA = g(ParamIDs::pitAttack); pitD = g(ParamIDs::pitDecay); pitS = g(ParamIDs::pitSustain); pitR = g(ParamIDs::pitRelease);
        pitEnvAmt = g(ParamIDs::pitEnvAmt);

        lfo1Shape = g(ParamIDs::lfo1Shape); lfo1Rate = g(ParamIDs::lfo1Rate); lfo1Depth = g(ParamIDs::lfo1Depth);
        lfo2Shape = g(ParamIDs::lfo2Shape); lfo2Rate = g(ParamIDs::lfo2Rate); lfo2Depth = g(ParamIDs::lfo2Depth);

        for (int i = 0; i < ModulationMatrix::kNumSlots; ++i) {
            mod[i].src = g(ParamIDs::modParam(i, "src"));
            mod[i].dst = g(ParamIDs::modParam(i, "dst"));
            mod[i].amt = g(ParamIDs::modParam(i, "amt"));
        }

        macroDarkness = g(ParamIDs::macroDarkness); macroDecay = g(ParamIDs::macroDecay);
        macroRuins = g(ParamIDs::macroRuins);       macroFrost = g(ParamIDs::macroFrost);
        macroDepth = g(ParamIDs::macroDepth);       macroAncient = g(ParamIDs::macroAncient);
        macroDrone = g(ParamIDs::macroDrone);       macroInstab = g(ParamIDs::macroInstab);
        macroDust = g(ParamIDs::macroDust);         macroVoid = g(ParamIDs::macroVoid);

        masterRuins = g(ParamIDs::masterRuins);     masterCathedral = g(ParamIDs::masterCathedral);
        masterTape = g(ParamIDs::masterTape);       masterFrost = g(ParamIDs::masterFrost);
        masterForgotten = g(ParamIDs::masterForgotten);

        ruinsAmount = g(ParamIDs::ruinsAmount);     ruinsMech = g(ParamIDs::ruinsMech);
        ruinsTapeWear = g(ParamIDs::ruinsTapeWear); ruinsSigDecay = g(ParamIDs::ruinsSigDecay);
        ruinsPitchDrift = g(ParamIDs::ruinsPitchDrift); ruinsVolInstab = g(ParamIDs::ruinsVolInstab);
        ruinsFreqLoss = g(ParamIDs::ruinsFreqLoss); ruinsCrackle = g(ParamIDs::ruinsCrackle);
        ruinsDust = g(ParamIDs::ruinsDust);         ruinsStatic = g(ParamIDs::ruinsStatic);
        ruinsAnalogDmg = g(ParamIDs::ruinsAnalogDmg); ruinsDigital = g(ParamIDs::ruinsDigital);
        degBitDepth = g(ParamIDs::degBitDepth);     degSRReduce = g(ParamIDs::degSRReduce);
        degClockInstab = g(ParamIDs::degClockInstab); degTubeDrive = g(ParamIDs::degTubeDrive);
        degTransDrive = g(ParamIDs::degTransDrive);

        cathAmount = g(ParamIDs::cathAmount);       cathSize = g(ParamIDs::cathSize);
        cathTime = g(ParamIDs::cathTime);           cathEarly = g(ParamIDs::cathEarly);
        cathLate = g(ParamIDs::cathLate);           cathDiffusion = g(ParamIDs::cathDiffusion);
        cathDamping = g(ParamIDs::cathDamping);     cathPreDelay = g(ParamIDs::cathPreDelay);
        cathWidth = g(ParamIDs::cathWidth);         cathDistance = g(ParamIDs::cathDistance);
        cathDarkness = g(ParamIDs::cathDarkness);   cathLowRes = g(ParamIDs::cathLowRes);
        cathLowCut = g(ParamIDs::cathLowCut);       cathHighCut = g(ParamIDs::cathHighCut);
        cathInfinite = g(ParamIDs::cathInfinite);   cathConvMix = g(ParamIDs::cathConvMix);
        cathIR = g(ParamIDs::cathIR);

        tapeAmount = g(ParamIDs::tapeAmount);       tapeModel = g(ParamIDs::tapeModel);
        tapeSat = g(ParamIDs::tapeSat);             tapeWow = g(ParamIDs::tapeWow);
        tapeFlutter = g(ParamIDs::tapeFlutter);     tapeSpeed = g(ParamIDs::tapeSpeed);
        tapeAge = g(ParamIDs::tapeAge);             tapeHiss = g(ParamIDs::tapeHiss);
        tapeCrackle = g(ParamIDs::tapeCrackle);     tapeDropouts = g(ParamIDs::tapeDropouts);
        tapeNoiseFloor = g(ParamIDs::tapeNoiseFloor); tapeFreqLoss = g(ParamIDs::tapeFreqLoss);
        tapeHeadBump = g(ParamIDs::tapeHeadBump);   tapeStereoInstab = g(ParamIDs::tapeStereoInstab);
        tapeMagDmg = g(ParamIDs::tapeMagDmg);       tapeStop = g(ParamIDs::tapeStop);

        frostAmount = g(ParamIDs::frostAmount);     frostIceRes = g(ParamIDs::frostIceRes);
        frostWidth = g(ParamIDs::frostWidth);       frostColdFlt = g(ParamIDs::frostColdFlt);
        frostMod = g(ParamIDs::frostMod);           frostAir = g(ParamIDs::frostAir);
        frostDelay = g(ParamIDs::frostDelay);       frostCrystal = g(ParamIDs::frostCrystal);
        frostTemp = g(ParamIDs::frostTemp);         frostWind = g(ParamIDs::frostWind);

        fxDist = g(ParamIDs::fxDist);               fxSat = g(ParamIDs::fxSat);
        fxChorusMix = g(ParamIDs::fxChorusMix);     fxChorusRate = g(ParamIDs::fxChorusRate);
        fxChorusDepth = g(ParamIDs::fxChorusDepth); fxFlangerMix = g(ParamIDs::fxFlangerMix);
        fxFlangerRate = g(ParamIDs::fxFlangerRate); fxFlangerFb = g(ParamIDs::fxFlangerFb);
        fxPhaserMix = g(ParamIDs::fxPhaserMix);     fxPhaserRate = g(ParamIDs::fxPhaserRate);
        fxPhaserFb = g(ParamIDs::fxPhaserFb);       fxShiftMix = g(ParamIDs::fxShiftMix);
        fxShiftHz = g(ParamIDs::fxShiftHz);         fxDelayMix = g(ParamIDs::fxDelayMix);
        fxDelayTime = g(ParamIDs::fxDelayTime);     fxDelayFb = g(ParamIDs::fxDelayFb);
        fxTapeEcho = g(ParamIDs::fxTapeEcho);       fxHallMix = g(ParamIDs::fxHallMix);
        fxHallSize = g(ParamIDs::fxHallSize);       fxHallDecay = g(ParamIDs::fxHallDecay);
        fxNoiseGen = g(ParamIDs::fxNoiseGen);       fxStereoWidth = g(ParamIDs::fxStereoWidth);
        fxDarkness = g(ParamIDs::fxDarkness);

        osAttackSharp = g(ParamIDs::osAttackSharp);       osUpperHarm = g(ParamIDs::osUpperHarm);
        osKeyDist = g(ParamIDs::osKeyDist);               osPitchInstab = g(ParamIDs::osPitchInstab);
        osAnalogSat = g(ParamIDs::osAnalogSat);           osCassetteCrunch = g(ParamIDs::osCassetteCrunch);
        osTransEmph = g(ParamIDs::osTransEmph);           osMonoWidth = g(ParamIDs::osMonoWidth);
        osTremDepth = g(ParamIDs::osTremDepth);           osOrganNasal = g(ParamIDs::osOrganNasal);
    }

    AbyssalPatchState readState() const noexcept {
        auto val = [](std::atomic<float>* ptr, float fallback) noexcept {
            return ptr ? ptr->load(std::memory_order_relaxed) : fallback;
        };
        AbyssalPatchState s;
        s.playMode = static_cast<VoicePlayMode>(static_cast<int>(val(playMode, 0.0f)));
        s.voice.synthMode = static_cast<SynthMode>(static_cast<int>(val(synthMode, 0.0f)));
        s.voice.glideTimeSec = val(glideTime, 0.0f);
        s.voice.velocitySens = val(velocitySens, 0.65f);
        s.fx.masterVolume = val(masterVolume, 0.80f);

        for (int i = 0; i < 3; ++i) {
            auto& o = s.voice.osc[static_cast<size_t>(i)];
            o.engineType   = static_cast<int>(val(osc[i].engine, 1.0f));
            o.waveform     = static_cast<int>(val(osc[i].wave, 5.0f));
            o.sampleIndex  = static_cast<int>(val(osc[i].sample, 0.0f));
            o.octave       = static_cast<int>(val(osc[i].oct, 0.0f));
            o.semitone     = static_cast<int>(val(osc[i].semi, 0.0f));
            o.fineCents    = val(osc[i].fine, 0.0f);
            o.detune       = val(osc[i].detune, 0.15f);
            o.level        = val(osc[i].level, i == 0 ? 0.8f : 0.0f);
            o.phaseOffset  = val(osc[i].phase, 0.0f);
            o.unisonVoices = static_cast<int>(val(osc[i].unison, 1.0f));
            o.wtPosition   = val(osc[i].wtPos, 0.25f);
            o.subLevel     = val(osc[i].sub, 0.0f);
            o.noiseLevel   = val(osc[i].noise, 0.0f);
            o.pan          = val(osc[i].pan, 0.0f);
        }

        s.voice.filter.type      = static_cast<int>(val(filterType, 4.0f));
        s.voice.filter.cutoffHz  = val(filterCutoff, 1200.0f);
        s.voice.filter.resonance = val(filterRes, 0.22f);
        s.voice.filter.drive     = val(filterDrive, 0.20f);
        s.voice.filter.envAmount = val(filterEnvAmt, 0.35f);
        s.voice.filter.keyTrack  = val(filterKeyTrack, 0.35f);

        s.voice.ampEnv    = { val(ampA, 0.05f), val(ampD, 0.8f), val(ampS, 0.7f), val(ampR, 1.8f) };
        s.voice.filterEnv = { val(fltA, 0.08f), val(fltD, 1.2f), val(fltS, 0.4f), val(fltR, 1.8f) };
        s.voice.pitchEnv  = { val(pitA, 0.01f), val(pitD, 0.3f), val(pitS, 0.0f), val(pitR, 0.5f) };
        s.voice.pitchEnvAmountSemi = val(pitEnvAmt, 0.0f);

        s.lfo1 = { static_cast<int>(val(lfo1Shape, 0.0f)), val(lfo1Rate, 0.12f), val(lfo1Depth, 0.30f) };
        s.lfo2 = { static_cast<int>(val(lfo2Shape, 5.0f)), val(lfo2Rate, 0.04f), val(lfo2Depth, 0.25f) };

        for (int i = 0; i < ModulationMatrix::kNumSlots; ++i) {
            s.voice.modMatrix[static_cast<size_t>(i)] = {
                static_cast<int>(val(mod[i].src, 0.0f)),
                static_cast<int>(val(mod[i].dst, 0.0f)),
                val(mod[i].amt, 0.0f)
            };
        }

        s.macros.darkness        = val(macroDarkness, 0.30f);
        s.macros.decay           = val(macroDecay, 0.20f);
        s.macros.ruins           = val(macroRuins, 0.25f);
        s.macros.frost           = val(macroFrost, 0.20f);
        s.macros.depth           = val(macroDepth, 0.45f);
        s.macros.ancient         = val(macroAncient, 0.35f);
        s.macros.drone           = val(macroDrone, 0.15f);
        s.macros.instability     = val(macroInstab, 0.15f);
        s.macros.dust            = val(macroDust, 0.18f);
        s.macros.voidMacro       = val(macroVoid, 0.25f);
        s.macros.masterRuins     = val(masterRuins, 0.30f);
        s.macros.masterCathedral = val(masterCathedral, 0.45f);
        s.macros.masterTape      = val(masterTape, 0.30f);
        s.macros.masterFrost     = val(masterFrost, 0.20f);
        s.macros.masterForgotten = val(masterForgotten, 0.25f);

        s.ruins.ruinsAmount       = val(ruinsAmount, 0.25f);
        s.ruins.mechanicalDamage  = val(ruinsMech, 0.15f);
        s.ruins.tapeWear          = val(ruinsTapeWear, 0.20f);
        s.ruins.signalDecay       = val(ruinsSigDecay, 0.10f);
        s.ruins.pitchDrift        = val(ruinsPitchDrift, 0.15f);
        s.ruins.volumeInstability = val(ruinsVolInstab, 0.10f);
        s.ruins.frequencyLoss     = val(ruinsFreqLoss, 0.20f);
        s.ruins.crackleAmount     = val(ruinsCrackle, 0.15f);
        s.ruins.dustAmount        = val(ruinsDust, 0.15f);
        s.ruins.staticNoise       = val(ruinsStatic, 0.08f);
        s.ruins.analogDamage      = val(ruinsAnalogDmg, 0.20f);
        s.ruins.digitalCorruption = val(ruinsDigital, 0.05f);
        s.ruins.bitDepth          = val(degBitDepth, 16.0f);
        s.ruins.sampleRateReduce  = val(degSRReduce, 0.0f);
        s.ruins.clockInstability  = val(degClockInstab, 0.0f);
        s.ruins.tubeDrive         = val(degTubeDrive, 0.15f);
        s.ruins.transistorDrive   = val(degTransDrive, 0.0f);

        s.cathedral.cathedralAmount = val(cathAmount, 0.45f);
        s.cathedral.size            = val(cathSize, 0.78f);
        s.cathedral.reverbTime      = val(cathTime, 0.72f);
        s.cathedral.earlyReflections= val(cathEarly, 0.45f);
        s.cathedral.lateReflections = val(cathLate, 0.80f);
        s.cathedral.diffusion       = val(cathDiffusion, 0.75f);
        s.cathedral.damping         = val(cathDamping, 0.65f);
        s.cathedral.preDelayMs      = val(cathPreDelay, 35.0f);
        s.cathedral.width           = val(cathWidth, 0.85f);
        s.cathedral.distance        = val(cathDistance, 0.45f);
        s.cathedral.darkness        = val(cathDarkness, 0.60f);
        s.cathedral.lowFreqResonance= val(cathLowRes, 0.40f);
        s.cathedral.lowCutHz        = val(cathLowCut, 45.0f);
        s.cathedral.highCutHz       = val(cathHighCut, 4200.0f);
        s.cathedral.infiniteSustain = val(cathInfinite, 0.0f) > 0.5f;
        s.cathedral.convMix         = val(cathConvMix, 0.25f);

        s.tape.tapeAmount        = val(tapeAmount, 0.30f);
        s.tape.model             = static_cast<int>(val(tapeModel, 0.0f));
        s.tape.saturation        = val(tapeSat, 0.35f);
        s.tape.wow               = val(tapeWow, 0.25f);
        s.tape.flutter           = val(tapeFlutter, 0.20f);
        s.tape.tapeSpeed         = val(tapeSpeed, 1.0f);
        s.tape.tapeAge           = val(tapeAge, 0.30f);
        s.tape.hiss              = val(tapeHiss, 0.20f);
        s.tape.crackle           = val(tapeCrackle, 0.15f);
        s.tape.dropouts          = val(tapeDropouts, 0.10f);
        s.tape.noiseFloor        = val(tapeNoiseFloor, 0.15f);
        s.tape.frequencyLoss     = val(tapeFreqLoss, 0.30f);
        s.tape.headBump          = val(tapeHeadBump, 0.35f);
        s.tape.stereoInstability = val(tapeStereoInstab, 0.20f);
        s.tape.magneticDamage    = val(tapeMagDmg, 0.15f);
        s.tape.tapeStop          = val(tapeStop, 0.0f) > 0.5f;

        s.frost.frostAmount      = val(frostAmount, 0.25f);
        s.frost.iceResonance     = val(frostIceRes, 0.35f);
        s.frost.frozenWidth      = val(frostWidth, 0.75f);
        s.frost.coldFilter       = val(frostColdFlt, 0.50f);
        s.frost.frozenModulation = val(frostMod, 0.30f);
        s.frost.airTexture       = val(frostAir, 0.25f);
        s.frost.frozenDelay      = val(frostDelay, 0.35f);
        s.frost.crystalDensity   = val(frostCrystal, 0.40f);
        s.frost.temperature      = val(frostTemp, 0.30f);
        s.frost.windAmount       = val(frostWind, 0.20f);

        s.fx.distortionDrive     = val(fxDist, 0.10f);
        s.fx.saturation          = val(fxSat, 0.15f);
        s.fx.chorusMix           = val(fxChorusMix, 0.15f);
        s.fx.chorusRate          = val(fxChorusRate, 0.35f);
        s.fx.chorusDepth         = val(fxChorusDepth, 0.40f);
        s.fx.flangerMix          = val(fxFlangerMix, 0.0f);
        s.fx.flangerRate         = val(fxFlangerRate, 0.18f);
        s.fx.flangerFeedback     = val(fxFlangerFb, 0.45f);
        s.fx.phaserMix           = val(fxPhaserMix, 0.0f);
        s.fx.phaserRate          = val(fxPhaserRate, 0.12f);
        s.fx.phaserFeedback      = val(fxPhaserFb, 0.40f);
        s.fx.freqShiftMix        = val(fxShiftMix, 0.0f);
        s.fx.freqShiftHz         = val(fxShiftHz, 0.0f);
        s.fx.delayMix            = val(fxDelayMix, 0.20f);
        s.fx.delayTimeSec        = val(fxDelayTime, 0.42f);
        s.fx.delayFeedback       = val(fxDelayFb, 0.42f);
        s.fx.tapeEchoMode        = val(fxTapeEcho, 1.0f) > 0.5f;
        s.fx.hallReverbMix       = val(fxHallMix, 0.20f);
        s.fx.hallSize            = val(fxHallSize, 0.60f);
        s.fx.hallDecay           = val(fxHallDecay, 0.55f);
        s.fx.noiseGenLevel       = val(fxNoiseGen, 0.0f);
        s.fx.stereoWidth         = val(fxStereoWidth, 1.0f);
        s.fx.masterDarkness      = val(fxDarkness, 0.25f);

        s.oldSchool.attackSharpness    = val(osAttackSharp, 0.0f);
        s.oldSchool.upperHarmonics     = val(osUpperHarm, 0.0f);
        s.oldSchool.keyboardDistortion = val(osKeyDist, 0.0f);
        s.oldSchool.pitchInstability   = val(osPitchInstab, 0.0f);
        s.oldSchool.analogSaturation   = val(osAnalogSat, 0.0f);
        s.oldSchool.cassetteCrunch     = val(osCassetteCrunch, 0.0f);
        s.oldSchool.transientEmphasis  = val(osTransEmph, 0.0f);
        s.oldSchool.monoWidth          = val(osMonoWidth, 1.0f);
        s.oldSchool.tremoloDepth       = val(osTremDepth, 0.0f);
        s.oldSchool.organNasality      = val(osOrganNasal, 0.0f);
        return s;
    }
};

inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    auto addF = [&](const juce::String& id, const juce::String& name, float minV, float maxV, float defV, float skew = 1.0f) {
        juce::NormalisableRange<float> rng(minV, maxV, 0.0001f, skew);
        p.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{ id, 1 }, name, rng, defV));
    };
    auto addI = [&](const juce::String& id, const juce::String& name, int minV, int maxV, int defV) {
        p.push_back(std::make_unique<juce::AudioParameterInt>(juce::ParameterID{ id, 1 }, name, minV, maxV, defV));
    };
    auto addC = [&](const juce::String& id, const juce::String& name, const juce::StringArray& choices, int defIdx) {
        p.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{ id, 1 }, name, choices, defIdx));
    };
    auto addB = [&](const juce::String& id, const juce::String& name, bool defV) {
        p.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{ id, 1 }, name, defV));
    };

    addC(ParamIDs::playMode, "Voice Mode", { "Poly 16", "Mono", "Legato" }, 0);
    addC(ParamIDs::synthMode, "Synthesis Mode", { "Ancient Analog", "Haunted Digital", "Medieval Texture", "Degraded Tape", "Old Keyboard" }, 0);
    addF(ParamIDs::glideTime, "Glide", 0.0f, 2.0f, 0.02f, 0.45f);
    addF(ParamIDs::velocitySens, "Velocity Sens", 0.0f, 1.0f, 0.65f);
    addF(ParamIDs::masterVolume, "Master Volume", 0.0f, 1.5f, 0.85f);

    const juce::StringArray engines { "Analog", "Wavetable", "Sample", "FM", "Additive", "Noise", "Granular", "Plucked String", "Medieval Wind" };
    const juce::StringArray waves {
        "Sine", "Triangle", "Saw", "Square", "Pulse", "Ancient Saw", "Hollow Pipe",
        "Funeral Bell", "Haunted Choir", "Medieval Organ", "Iron Cathedral", "Sub Abyss", "Corrupted Tape", "Abyssal Drone"
    };
    const juce::StringArray samples {
        "Medieval Bells", "Church Organ", "Harpsichord", "Ancient Piano", "Choir Textures",
        "Wind", "Thunder", "Rain", "Fire", "Stone Ambience", "Metallic Impacts",
        "Distant Drones", "Creaking Doors", "Dark Atmos",
        "Medieval Lute", "Ancient Harp", "Wooden Recorder", "Harmonium", "Dulcimer & Psaltery", "Hurdy-Gurdy"
    };

    for (int i = 0; i < 3; ++i) {
        juce::String pre = "Osc " + juce::String(i + 1) + " ";
        addC(ParamIDs::oscParam(i, "engine"), pre + "Engine", engines, i == 2 ? 2 : 1);
        addC(ParamIDs::oscParam(i, "wave"), pre + "Waveform", waves, i == 0 ? 5 : 13);
        addC(ParamIDs::oscParam(i, "sample"), pre + "Sample", samples, i == 2 ? 11 : 0);
        addI(ParamIDs::oscParam(i, "oct"), pre + "Octave", -3, 3, i == 0 ? -1 : 0);
        addI(ParamIDs::oscParam(i, "semi"), pre + "Semitone", -12, 12, i == 1 ? 7 : 0);
        addF(ParamIDs::oscParam(i, "fine"), pre + "Fine", -100.0f, 100.0f, i == 1 ? -6.0f : 0.0f);
        addF(ParamIDs::oscParam(i, "detune"), pre + "Detune", 0.0f, 1.0f, 0.18f);
        addF(ParamIDs::oscParam(i, "level"), pre + "Level", 0.0f, 1.0f, i == 0 ? 0.80f : (i == 1 ? 0.45f : 0.25f));
        addF(ParamIDs::oscParam(i, "phase"), pre + "Phase", 0.0f, 1.0f, 0.0f);
        addI(ParamIDs::oscParam(i, "unison"), pre + "Unison", 1, 7, i == 0 ? 3 : 1);
        addF(ParamIDs::oscParam(i, "wtPos"), pre + "WT / Shape", 0.0f, 1.0f, 0.30f);
        addF(ParamIDs::oscParam(i, "sub"), pre + "Sub", 0.0f, 1.0f, i == 0 ? 0.30f : 0.0f);
        addF(ParamIDs::oscParam(i, "noise"), pre + "Noise", 0.0f, 1.0f, 0.0f);
        addF(ParamIDs::oscParam(i, "pan"), pre + "Pan", -1.0f, 1.0f, i == 1 ? -0.25f : (i == 2 ? 0.25f : 0.0f));
    }

    addC(ParamIDs::filterType, "Filter Type", { "Low-Pass", "High-Pass", "Band-Pass", "Notch", "Ladder 24dB", "Dark SVF" }, 4);
    addF(ParamIDs::filterCutoff, "Filter Cutoff", 40.0f, 16000.0f, 1150.0f, 0.28f);
    addF(ParamIDs::filterRes, "Filter Resonance", 0.0f, 0.96f, 0.24f);
    addF(ParamIDs::filterDrive, "Filter Drive", 0.0f, 1.0f, 0.25f);
    addF(ParamIDs::filterEnvAmt, "Filter Env Amt", -1.0f, 1.0f, 0.35f);
    addF(ParamIDs::filterKeyTrack, "Filter Key Track", 0.0f, 1.0f, 0.35f);

    addF(ParamIDs::ampAttack, "Amp Attack", 0.002f, 8.0f, 0.45f, 0.35f);
    addF(ParamIDs::ampDecay, "Amp Decay", 0.01f, 8.0f, 1.60f, 0.35f);
    addF(ParamIDs::ampSustain, "Amp Sustain", 0.0f, 1.0f, 0.78f);
    addF(ParamIDs::ampRelease, "Amp Release", 0.01f, 12.0f, 2.80f, 0.35f);

    addF(ParamIDs::fltAttack, "Filter Attack", 0.002f, 8.0f, 0.65f, 0.35f);
    addF(ParamIDs::fltDecay, "Filter Decay", 0.01f, 8.0f, 1.80f, 0.35f);
    addF(ParamIDs::fltSustain, "Filter Sustain", 0.0f, 1.0f, 0.38f);
    addF(ParamIDs::fltRelease, "Filter Release", 0.01f, 12.0f, 2.60f, 0.35f);

    addF(ParamIDs::pitAttack, "Pitch Attack", 0.002f, 5.0f, 0.02f, 0.35f);
    addF(ParamIDs::pitDecay, "Pitch Decay", 0.01f, 5.0f, 0.40f, 0.35f);
    addF(ParamIDs::pitSustain, "Pitch Sustain", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::pitRelease, "Pitch Release", 0.01f, 8.0f, 0.60f, 0.35f);
    addF(ParamIDs::pitEnvAmt, "Pitch Env Amt", -24.0f, 24.0f, 0.0f);

    const juce::StringArray lfoShapes { "Sine", "Triangle", "Saw", "Square", "S&H", "Smooth Rnd" };
    addC(ParamIDs::lfo1Shape, "LFO 1 Shape", lfoShapes, 0);
    addF(ParamIDs::lfo1Rate, "LFO 1 Rate", 0.005f, 20.0f, 0.12f, 0.30f);
    addF(ParamIDs::lfo1Depth, "LFO 1 Depth", 0.0f, 1.0f, 0.30f);
    addC(ParamIDs::lfo2Shape, "LFO 2 Shape", lfoShapes, 5);
    addF(ParamIDs::lfo2Rate, "LFO 2 Rate", 0.005f, 20.0f, 0.04f, 0.30f);
    addF(ParamIDs::lfo2Depth, "LFO 2 Depth", 0.0f, 1.0f, 0.25f);

    const juce::StringArray modSources { "None", "LFO 1", "LFO 2", "Filter Env", "Pitch Env", "Velocity", "Mod Wheel", "Random S&H", "Slow Drift" };
    const juce::StringArray modDests   { "None", "Pitch", "Cutoff", "Osc Vol", "Pan", "WT Pos", "Noise", "Degrad", "Reverb", "Chorus" };
    for (int i = 0; i < ModulationMatrix::kNumSlots; ++i) {
        juce::String pre = "Mod " + juce::String(i + 1) + " ";
        int defS = (i == 0 ? 1 : (i == 1 ? 2 : (i == 2 ? 8 : 0)));
        int defD = (i == 0 ? 2 : (i == 1 ? 5 : (i == 2 ? 1 : 0)));
        float defA = (i == 0 ? 0.25f : (i == 1 ? 0.30f : (i == 2 ? 0.04f : 0.0f)));
        addC(ParamIDs::modParam(i, "src"), pre + "Source", modSources, defS);
        addC(ParamIDs::modParam(i, "dst"), pre + "Dest", modDests, defD);
        addF(ParamIDs::modParam(i, "amt"), pre + "Amount", -1.0f, 1.0f, defA);
    }

    // 10 Dungeon Synth Macros (default 0 so presets control exact atmosphere)
    addF(ParamIDs::macroDarkness, "DARKNESS", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroDecay,    "DECAY",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroRuins,    "RUINS",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroFrost,    "FROST",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroDepth,    "DEPTH",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroAncient,  "ANCIENT",  0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroDrone,    "DRONE",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroInstab,   "INSTABILITY", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroDust,     "DUST",     0.0f, 1.0f, 0.0f);
    addF(ParamIDs::macroVoid,     "VOID",     0.0f, 1.0f, 0.0f);

    // 5 Master Atmosphere Signature Macros
    addF(ParamIDs::masterRuins,     "MASTER RUINS",     0.0f, 1.0f, 0.0f);
    addF(ParamIDs::masterCathedral, "MASTER CATHEDRAL", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::masterTape,      "MASTER TAPE",      0.0f, 1.0f, 0.0f);
    addF(ParamIDs::masterFrost,     "MASTER FROST",     0.0f, 1.0f, 0.0f);
    addF(ParamIDs::masterForgotten, "MASTER FORGOTTEN", 0.0f, 1.0f, 0.0f);

    // Ruins Engine
    addF(ParamIDs::ruinsAmount,    "Ruins Amount", 0.0f, 1.0f, 0.25f);
    addF(ParamIDs::ruinsMech,      "Mechanical Damage", 0.0f, 1.0f, 0.12f);
    addF(ParamIDs::ruinsTapeWear,  "Tape Wear", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::ruinsSigDecay,  "Signal Decay", 0.0f, 1.0f, 0.08f);
    addF(ParamIDs::ruinsPitchDrift,"Random Pitch Drift", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::ruinsVolInstab, "Volume Instability", 0.0f, 1.0f, 0.10f);
    addF(ParamIDs::ruinsFreqLoss,  "Frequency Loss", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::ruinsCrackle,   "Crackle Amount", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::ruinsDust,      "Dust Amount", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::ruinsStatic,    "Static Noise", 0.0f, 1.0f, 0.08f);
    addF(ParamIDs::ruinsAnalogDmg, "Analog Damage", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::ruinsDigital,   "Digital Corruption", 0.0f, 1.0f, 0.04f);
    addF(ParamIDs::degBitDepth,    "Bitcrusher Bits", 1.0f, 16.0f, 16.0f);
    addF(ParamIDs::degSRReduce,    "Sample Rate Reduce", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::degClockInstab, "Clock Instability", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::degTubeDrive,   "Tube Distortion", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::degTransDrive,  "Transistor Drive", 0.0f, 1.0f, 0.0f);

    // Cathedral Engine
    addF(ParamIDs::cathAmount,    "Cathedral Mix", 0.0f, 1.0f, 0.45f);
    addF(ParamIDs::cathSize,      "Cathedral Size", 0.0f, 1.0f, 0.78f);
    addF(ParamIDs::cathTime,      "Reverb Time", 0.0f, 0.99f, 0.74f);
    addF(ParamIDs::cathEarly,     "Early Reflections", 0.0f, 1.0f, 0.45f);
    addF(ParamIDs::cathLate,      "Late Reflections", 0.0f, 1.0f, 0.80f);
    addF(ParamIDs::cathDiffusion, "Diffusion", 0.0f, 1.0f, 0.75f);
    addF(ParamIDs::cathDamping,   "Damping", 0.0f, 1.0f, 0.65f);
    addF(ParamIDs::cathPreDelay,  "Pre-delay", 0.0f, 250.0f, 35.0f);
    addF(ParamIDs::cathWidth,     "Cathedral Width", 0.0f, 1.0f, 0.85f);
    addF(ParamIDs::cathDistance,  "Distance", 0.0f, 1.0f, 0.40f);
    addF(ParamIDs::cathDarkness,  "Cathedral Darkness", 0.0f, 1.0f, 0.60f);
    addF(ParamIDs::cathLowRes,    "Low Freq Resonance", 0.0f, 1.0f, 0.40f);
    addF(ParamIDs::cathLowCut,    "Reverb Low Cut", 20.0f, 500.0f, 45.0f, 0.4f);
    addF(ParamIDs::cathHighCut,   "Reverb High Cut", 600.0f, 16000.0f, 4200.0f, 0.4f);
    addB(ParamIDs::cathInfinite,  "Infinite Sustain", false);
    addF(ParamIDs::cathConvMix,   "Cathedral IR Mix", 0.0f, 1.0f, 0.25f);
    addC(ParamIDs::cathIR,        "Cathedral IR Space", { "Abandoned Cathedral", "Underground Crypt", "Ancient Monastery" }, 0);

    // Tape Corruption Engine
    addF(ParamIDs::tapeAmount,       "Tape Amount", 0.0f, 1.0f, 0.30f);
    addC(ParamIDs::tapeModel,        "Tape Model", { "Old Cassette", "Damaged Reel", "Forgotten Archive" }, 0);
    addF(ParamIDs::tapeSat,          "Tape Saturation", 0.0f, 1.0f, 0.35f);
    addF(ParamIDs::tapeWow,          "Tape Wow", 0.0f, 1.0f, 0.25f);
    addF(ParamIDs::tapeFlutter,      "Tape Flutter", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::tapeSpeed,        "Tape Speed", 0.25f, 1.50f, 1.0f);
    addF(ParamIDs::tapeAge,          "Tape Age", 0.0f, 1.0f, 0.30f);
    addF(ParamIDs::tapeHiss,         "Tape Hiss", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::tapeCrackle,      "Tape Crackle", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::tapeDropouts,     "Tape Dropouts", 0.0f, 1.0f, 0.10f);
    addF(ParamIDs::tapeNoiseFloor,   "Tape Noise Floor", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::tapeFreqLoss,     "Tape Freq Loss", 0.0f, 1.0f, 0.30f);
    addF(ParamIDs::tapeHeadBump,     "Tape Head Bump", 0.0f, 1.0f, 0.35f);
    addF(ParamIDs::tapeStereoInstab, "Tape Azimuth Drift", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::tapeMagDmg,       "Magnetic Damage", 0.0f, 1.0f, 0.15f);
    addB(ParamIDs::tapeStop,         "Tape Stop", false);

    // Frost Engine
    addF(ParamIDs::frostAmount,  "Frost Amount", 0.0f, 1.0f, 0.25f);
    addF(ParamIDs::frostIceRes,  "Ice Resonance", 0.0f, 1.0f, 0.35f);
    addF(ParamIDs::frostWidth,   "Frozen Width", 0.0f, 1.0f, 0.75f);
    addF(ParamIDs::frostColdFlt, "Cold Filter", 0.0f, 1.0f, 0.50f);
    addF(ParamIDs::frostMod,     "Frozen Modulation", 0.0f, 1.0f, 0.30f);
    addF(ParamIDs::frostAir,     "Air Texture", 0.0f, 1.0f, 0.25f);
    addF(ParamIDs::frostDelay,   "Frozen Delay", 0.0f, 1.0f, 0.35f);
    addF(ParamIDs::frostCrystal, "Crystal Density", 0.0f, 1.0f, 0.40f);
    addF(ParamIDs::frostTemp,    "Temperature", 0.0f, 1.0f, 0.30f);
    addF(ParamIDs::frostWind,    "Wind Amount", 0.0f, 1.0f, 0.20f);

    // Effects Rack
    addF(ParamIDs::fxDist,       "Distortion", 0.0f, 1.0f, 0.10f);
    addF(ParamIDs::fxSat,        "Saturation", 0.0f, 1.0f, 0.15f);
    addF(ParamIDs::fxChorusMix,  "Chorus Mix", 0.0f, 1.0f, 0.18f);
    addF(ParamIDs::fxChorusRate, "Chorus Rate", 0.05f, 5.0f, 0.35f, 0.4f);
    addF(ParamIDs::fxChorusDepth,"Chorus Depth", 0.0f, 1.0f, 0.40f);
    addF(ParamIDs::fxFlangerMix, "Flanger Mix", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::fxFlangerRate,"Flanger Rate", 0.02f, 3.0f, 0.18f, 0.4f);
    addF(ParamIDs::fxFlangerFb,  "Flanger Fb", 0.0f, 0.85f, 0.45f);
    addF(ParamIDs::fxPhaserMix,  "Phaser Mix", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::fxPhaserRate, "Phaser Rate", 0.02f, 3.0f, 0.12f, 0.4f);
    addF(ParamIDs::fxPhaserFb,   "Phaser Fb", 0.0f, 0.82f, 0.40f);
    addF(ParamIDs::fxShiftMix,   "Freq Shift Mix", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::fxShiftHz,    "Freq Shift Hz", -150.0f, 150.0f, 0.0f);
    addF(ParamIDs::fxDelayMix,   "Delay Mix", 0.0f, 1.0f, 0.20f);
    addF(ParamIDs::fxDelayTime,  "Delay Time", 0.05f, 1.50f, 0.42f);
    addF(ParamIDs::fxDelayFb,    "Delay Feedback", 0.0f, 0.90f, 0.42f);
    addB(ParamIDs::fxTapeEcho,   "Tape Echo Mode", true);
    addF(ParamIDs::fxHallMix,    "Dark Hall Mix", 0.0f, 1.0f, 0.22f);
    addF(ParamIDs::fxHallSize,   "Dark Hall Size", 0.0f, 1.0f, 0.65f);
    addF(ParamIDs::fxHallDecay,  "Dark Hall Decay", 0.0f, 1.0f, 0.58f);
    addF(ParamIDs::fxNoiseGen,   "Global Noise", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::fxStereoWidth,"Stereo Width", 0.0f, 2.0f, 1.05f);
    addF(ParamIDs::fxDarkness,   "Master Tone Dark", 0.0f, 1.0f, 0.25f);

    addF(ParamIDs::osAttackSharp,    "Attack Sharpness",   0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osUpperHarm,      "Upper Harmonics",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osKeyDist,        "Keyboard Distortion",0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osPitchInstab,    "Pitch Instability",  0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osAnalogSat,      "Analog Saturation",  0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osCassetteCrunch, "Cassette Crunch",    0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osTransEmph,      "Transient Emphasis", 0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osMonoWidth,      "Mono Width",         0.0f, 1.0f, 1.0f);
    addF(ParamIDs::osTremDepth,      "Tremolo Depth",      0.0f, 1.0f, 0.0f);
    addF(ParamIDs::osOrganNasal,     "Organ Nasality",     0.0f, 1.0f, 0.0f);

    return { p.begin(), p.end() };
}

inline void applyPatchStateToAPVTS(juce::AudioProcessorValueTreeState& apvts, const AbyssalPatchState& s, int irIndex = 0) {
    auto setRaw = [&apvts](const juce::String& id, float plainVal) {
        if (auto* param = apvts.getParameter(id)) {
            param->setValueNotifyingHost(param->convertTo0to1(plainVal));
        }
    };

    setRaw(ParamIDs::playMode, static_cast<float>(static_cast<int>(s.playMode)));
    setRaw(ParamIDs::synthMode, static_cast<float>(static_cast<int>(s.voice.synthMode)));
    setRaw(ParamIDs::glideTime, s.voice.glideTimeSec);
    setRaw(ParamIDs::velocitySens, s.voice.velocitySens);
    setRaw(ParamIDs::masterVolume, s.fx.masterVolume);

    for (int i = 0; i < 3; ++i) {
        const auto& o = s.voice.osc[static_cast<size_t>(i)];
        setRaw(ParamIDs::oscParam(i, "engine"), static_cast<float>(o.engineType));
        setRaw(ParamIDs::oscParam(i, "wave"),   static_cast<float>(o.waveform));
        setRaw(ParamIDs::oscParam(i, "sample"), static_cast<float>(o.sampleIndex));
        setRaw(ParamIDs::oscParam(i, "oct"),    static_cast<float>(o.octave));
        setRaw(ParamIDs::oscParam(i, "semi"),   static_cast<float>(o.semitone));
        setRaw(ParamIDs::oscParam(i, "fine"),   o.fineCents);
        setRaw(ParamIDs::oscParam(i, "detune"), o.detune);
        setRaw(ParamIDs::oscParam(i, "level"),  o.level);
        setRaw(ParamIDs::oscParam(i, "phase"),  o.phaseOffset);
        setRaw(ParamIDs::oscParam(i, "unison"), static_cast<float>(o.unisonVoices));
        setRaw(ParamIDs::oscParam(i, "wtPos"),  o.wtPosition);
        setRaw(ParamIDs::oscParam(i, "sub"),    o.subLevel);
        setRaw(ParamIDs::oscParam(i, "noise"),  o.noiseLevel);
        setRaw(ParamIDs::oscParam(i, "pan"),    o.pan);
    }

    setRaw(ParamIDs::filterType, static_cast<float>(s.voice.filter.type));
    setRaw(ParamIDs::filterCutoff, s.voice.filter.cutoffHz);
    setRaw(ParamIDs::filterRes, s.voice.filter.resonance);
    setRaw(ParamIDs::filterDrive, s.voice.filter.drive);
    setRaw(ParamIDs::filterEnvAmt, s.voice.filter.envAmount);
    setRaw(ParamIDs::filterKeyTrack, s.voice.filter.keyTrack);

    setRaw(ParamIDs::ampAttack, s.voice.ampEnv.attack);
    setRaw(ParamIDs::ampDecay, s.voice.ampEnv.decay);
    setRaw(ParamIDs::ampSustain, s.voice.ampEnv.sustain);
    setRaw(ParamIDs::ampRelease, s.voice.ampEnv.release);

    setRaw(ParamIDs::fltAttack, s.voice.filterEnv.attack);
    setRaw(ParamIDs::fltDecay, s.voice.filterEnv.decay);
    setRaw(ParamIDs::fltSustain, s.voice.filterEnv.sustain);
    setRaw(ParamIDs::fltRelease, s.voice.filterEnv.release);

    setRaw(ParamIDs::pitAttack, s.voice.pitchEnv.attack);
    setRaw(ParamIDs::pitDecay, s.voice.pitchEnv.decay);
    setRaw(ParamIDs::pitSustain, s.voice.pitchEnv.sustain);
    setRaw(ParamIDs::pitRelease, s.voice.pitchEnv.release);
    setRaw(ParamIDs::pitEnvAmt, s.voice.pitchEnvAmountSemi);

    setRaw(ParamIDs::lfo1Shape, static_cast<float>(s.lfo1.shape));
    setRaw(ParamIDs::lfo1Rate, s.lfo1.rateHz);
    setRaw(ParamIDs::lfo1Depth, s.lfo1.depth);
    setRaw(ParamIDs::lfo2Shape, static_cast<float>(s.lfo2.shape));
    setRaw(ParamIDs::lfo2Rate, s.lfo2.rateHz);
    setRaw(ParamIDs::lfo2Depth, s.lfo2.depth);

    for (int i = 0; i < ModulationMatrix::kNumSlots; ++i) {
        const auto& m = s.voice.modMatrix[static_cast<size_t>(i)];
        setRaw(ParamIDs::modParam(i, "src"), static_cast<float>(m.source));
        setRaw(ParamIDs::modParam(i, "dst"), static_cast<float>(m.dest));
        setRaw(ParamIDs::modParam(i, "amt"), m.amount);
    }

    setRaw(ParamIDs::macroDarkness, s.macros.darkness);
    setRaw(ParamIDs::macroDecay, s.macros.decay);
    setRaw(ParamIDs::macroRuins, s.macros.ruins);
    setRaw(ParamIDs::macroFrost, s.macros.frost);
    setRaw(ParamIDs::macroDepth, s.macros.depth);
    setRaw(ParamIDs::macroAncient, s.macros.ancient);
    setRaw(ParamIDs::macroDrone, s.macros.drone);
    setRaw(ParamIDs::macroInstab, s.macros.instability);
    setRaw(ParamIDs::macroDust, s.macros.dust);
    setRaw(ParamIDs::macroVoid, s.macros.voidMacro);
    setRaw(ParamIDs::masterRuins, s.macros.masterRuins);
    setRaw(ParamIDs::masterCathedral, s.macros.masterCathedral);
    setRaw(ParamIDs::masterTape, s.macros.masterTape);
    setRaw(ParamIDs::masterFrost, s.macros.masterFrost);
    setRaw(ParamIDs::masterForgotten, s.macros.masterForgotten);

    setRaw(ParamIDs::ruinsAmount, s.ruins.ruinsAmount);
    setRaw(ParamIDs::ruinsMech, s.ruins.mechanicalDamage);
    setRaw(ParamIDs::ruinsTapeWear, s.ruins.tapeWear);
    setRaw(ParamIDs::ruinsSigDecay, s.ruins.signalDecay);
    setRaw(ParamIDs::ruinsPitchDrift, s.ruins.pitchDrift);
    setRaw(ParamIDs::ruinsVolInstab, s.ruins.volumeInstability);
    setRaw(ParamIDs::ruinsFreqLoss, s.ruins.frequencyLoss);
    setRaw(ParamIDs::ruinsCrackle, s.ruins.crackleAmount);
    setRaw(ParamIDs::ruinsDust, s.ruins.dustAmount);
    setRaw(ParamIDs::ruinsStatic, s.ruins.staticNoise);
    setRaw(ParamIDs::ruinsAnalogDmg, s.ruins.analogDamage);
    setRaw(ParamIDs::ruinsDigital, s.ruins.digitalCorruption);
    setRaw(ParamIDs::degBitDepth, s.ruins.bitDepth);
    setRaw(ParamIDs::degSRReduce, s.ruins.sampleRateReduce);
    setRaw(ParamIDs::degClockInstab, s.ruins.clockInstability);
    setRaw(ParamIDs::degTubeDrive, s.ruins.tubeDrive);
    setRaw(ParamIDs::degTransDrive, s.ruins.transistorDrive);

    setRaw(ParamIDs::cathAmount, s.cathedral.cathedralAmount);
    setRaw(ParamIDs::cathSize, s.cathedral.size);
    setRaw(ParamIDs::cathTime, s.cathedral.reverbTime);
    setRaw(ParamIDs::cathEarly, s.cathedral.earlyReflections);
    setRaw(ParamIDs::cathLate, s.cathedral.lateReflections);
    setRaw(ParamIDs::cathDiffusion, s.cathedral.diffusion);
    setRaw(ParamIDs::cathDamping, s.cathedral.damping);
    setRaw(ParamIDs::cathPreDelay, s.cathedral.preDelayMs);
    setRaw(ParamIDs::cathWidth, s.cathedral.width);
    setRaw(ParamIDs::cathDistance, s.cathedral.distance);
    setRaw(ParamIDs::cathDarkness, s.cathedral.darkness);
    setRaw(ParamIDs::cathLowRes, s.cathedral.lowFreqResonance);
    setRaw(ParamIDs::cathLowCut, s.cathedral.lowCutHz);
    setRaw(ParamIDs::cathHighCut, s.cathedral.highCutHz);
    setRaw(ParamIDs::cathInfinite, s.cathedral.infiniteSustain ? 1.0f : 0.0f);
    setRaw(ParamIDs::cathConvMix, s.cathedral.convMix);
    setRaw(ParamIDs::cathIR, static_cast<float>(irIndex));

    setRaw(ParamIDs::tapeAmount, s.tape.tapeAmount);
    setRaw(ParamIDs::tapeModel, static_cast<float>(s.tape.model));
    setRaw(ParamIDs::tapeSat, s.tape.saturation);
    setRaw(ParamIDs::tapeWow, s.tape.wow);
    setRaw(ParamIDs::tapeFlutter, s.tape.flutter);
    setRaw(ParamIDs::tapeSpeed, s.tape.tapeSpeed);
    setRaw(ParamIDs::tapeAge, s.tape.tapeAge);
    setRaw(ParamIDs::tapeHiss, s.tape.hiss);
    setRaw(ParamIDs::tapeCrackle, s.tape.crackle);
    setRaw(ParamIDs::tapeDropouts, s.tape.dropouts);
    setRaw(ParamIDs::tapeNoiseFloor, s.tape.noiseFloor);
    setRaw(ParamIDs::tapeFreqLoss, s.tape.frequencyLoss);
    setRaw(ParamIDs::tapeHeadBump, s.tape.headBump);
    setRaw(ParamIDs::tapeStereoInstab, s.tape.stereoInstability);
    setRaw(ParamIDs::tapeMagDmg, s.tape.magneticDamage);
    setRaw(ParamIDs::tapeStop, s.tape.tapeStop ? 1.0f : 0.0f);

    setRaw(ParamIDs::frostAmount, s.frost.frostAmount);
    setRaw(ParamIDs::frostIceRes, s.frost.iceResonance);
    setRaw(ParamIDs::frostWidth, s.frost.frozenWidth);
    setRaw(ParamIDs::frostColdFlt, s.frost.coldFilter);
    setRaw(ParamIDs::frostMod, s.frost.frozenModulation);
    setRaw(ParamIDs::frostAir, s.frost.airTexture);
    setRaw(ParamIDs::frostDelay, s.frost.frozenDelay);
    setRaw(ParamIDs::frostCrystal, s.frost.crystalDensity);
    setRaw(ParamIDs::frostTemp, s.frost.temperature);
    setRaw(ParamIDs::frostWind, s.frost.windAmount);

    setRaw(ParamIDs::fxDist, s.fx.distortionDrive);
    setRaw(ParamIDs::fxSat, s.fx.saturation);
    setRaw(ParamIDs::fxChorusMix, s.fx.chorusMix);
    setRaw(ParamIDs::fxChorusRate, s.fx.chorusRate);
    setRaw(ParamIDs::fxChorusDepth, s.fx.chorusDepth);
    setRaw(ParamIDs::fxFlangerMix, s.fx.flangerMix);
    setRaw(ParamIDs::fxFlangerRate, s.fx.flangerRate);
    setRaw(ParamIDs::fxFlangerFb, s.fx.flangerFeedback);
    setRaw(ParamIDs::fxPhaserMix, s.fx.phaserMix);
    setRaw(ParamIDs::fxPhaserRate, s.fx.phaserRate);
    setRaw(ParamIDs::fxPhaserFb, s.fx.phaserFeedback);
    setRaw(ParamIDs::fxShiftMix, s.fx.freqShiftMix);
    setRaw(ParamIDs::fxShiftHz, s.fx.freqShiftHz);
    setRaw(ParamIDs::fxDelayMix, s.fx.delayMix);
    setRaw(ParamIDs::fxDelayTime, s.fx.delayTimeSec);
    setRaw(ParamIDs::fxDelayFb, s.fx.delayFeedback);
    setRaw(ParamIDs::fxTapeEcho, s.fx.tapeEchoMode ? 1.0f : 0.0f);
    setRaw(ParamIDs::fxHallMix, s.fx.hallReverbMix);
    setRaw(ParamIDs::fxHallSize, s.fx.hallSize);
    setRaw(ParamIDs::fxHallDecay, s.fx.hallDecay);
    setRaw(ParamIDs::fxNoiseGen, s.fx.noiseGenLevel);
    setRaw(ParamIDs::fxStereoWidth, s.fx.stereoWidth);
    setRaw(ParamIDs::fxDarkness, s.fx.masterDarkness);

    setRaw(ParamIDs::osAttackSharp, s.oldSchool.attackSharpness);
    setRaw(ParamIDs::osUpperHarm, s.oldSchool.upperHarmonics);
    setRaw(ParamIDs::osKeyDist, s.oldSchool.keyboardDistortion);
    setRaw(ParamIDs::osPitchInstab, s.oldSchool.pitchInstability);
    setRaw(ParamIDs::osAnalogSat, s.oldSchool.analogSaturation);
    setRaw(ParamIDs::osCassetteCrunch, s.oldSchool.cassetteCrunch);
    setRaw(ParamIDs::osTransEmph, s.oldSchool.transientEmphasis);
    setRaw(ParamIDs::osMonoWidth, s.oldSchool.monoWidth);
    setRaw(ParamIDs::osTremDepth, s.oldSchool.tremoloDepth);
    setRaw(ParamIDs::osOrganNasal, s.oldSchool.organNasality);
}

} // namespace abyssal
