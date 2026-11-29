#include "PluginEditor.h"
#include "BinaryData.h"

namespace abyssal {

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor(AbyssalAudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      midiKeyboard(p.getKeyboardState()) {
    setLookAndFeel(&lnf);

    cathedralBg = juce::ImageFileFormat::loadFrom(BinaryData::cathedral_bg_png, BinaryData::cathedral_bg_pngSize);

    auto& apvts = processor.getAPVTS();

    // --- TOP BAR ---
    synthModeBox = std::make_unique<LabeledCombo>(apvts, ParamIDs::synthMode, "SYNTH MODE");
    playModeBox  = std::make_unique<LabeledCombo>(apvts, ParamIDs::playMode, "VOICE");
    glideKnob    = std::make_unique<AbyssalKnob>(apvts, ParamIDs::glideTime, "GLIDE");
    masterVolKnob= std::make_unique<AbyssalKnob>(apvts, ParamIDs::masterVolume, "MASTER", Theme::bloodBright);
    addAndMakeVisible(*synthModeBox);
    addAndMakeVisible(*playModeBox);
    addAndMakeVisible(*glideKnob);
    addAndMakeVisible(*masterVolKnob);
    addAndMakeVisible(meter);

    prevPresetBtn.setButtonText("<");
    nextPresetBtn.setButtonText(">");
    favStarBtn.setButtonText("*");
    abBtn.setButtonText("A / B");
    copyAbBtn.setButtonText("A > B");
    savePresetBtn.setButtonText("SAVE");
    for (auto* b : { &prevPresetBtn, &nextPresetBtn, &presetTitleBtn, &favStarBtn, &abBtn, &copyAbBtn, &savePresetBtn })
        addAndMakeVisible(*b);

    prevPresetBtn.onClick = [this]() { processor.getPresetManager().prevPreset(); refreshPresetHeader(); };
    nextPresetBtn.onClick = [this]() { processor.getPresetManager().nextPreset(); refreshPresetHeader(); };
    presetTitleBtn.onClick = [this]() { switchTab(6); };
    favStarBtn.onClick = [this]() {
        auto& pm = processor.getPresetManager();
        pm.toggleFavorite(pm.getCurrentIndex());
        refreshPresetHeader();
        if (pagePresets) pagePresets->refreshFilter();
    };
    abBtn.onClick = [this]() {
        processor.getPresetManager().toggleAB();
        abBtn.setToggleState(processor.getPresetManager().isCurrentlySlotB(), juce::dontSendNotification);
        refreshPresetHeader();
    };
    copyAbBtn.onClick = [this]() { processor.getPresetManager().copyAToB(); };
    savePresetBtn.onClick = [this]() { openSavePresetDialog(); };

    // --- TABS ---
    const char* tabNames[7] = { "SYNTHESIS", "MOD & FX", "RUINS & TAPE", "CATHEDRAL & FROST", "OLD-SCHOOL", "FORGOTTEN GEN", "PRESET VAULT" };
    for (int i = 0; i < 7; ++i) {
        tabButtons[static_cast<size_t>(i)].setButtonText(tabNames[i]);
        tabButtons[static_cast<size_t>(i)].setClickingTogglesState(true);
        tabButtons[static_cast<size_t>(i)].onClick = [this, i]() { switchTab(i); };
        addAndMakeVisible(tabButtons[static_cast<size_t>(i)]);
    }

    addAndMakeVisible(pageSynthesis);
    addChildComponent(pageModFx);
    addChildComponent(pageRuinsTape);
    addChildComponent(pageCathedralFrost);
    addChildComponent(pageOldSchool);
    addChildComponent(pageForgottenGen);
    pagePresets = std::make_unique<PresetVaultPanel>(
        processor.getPresetManager(),
        [this]() { refreshPresetHeader(); },
        [this](int slot, const juce::File& file) {
            processor.getSynth().getSampleLibrary().loadWavFile(slot, file.getFullPathName().toStdString());
        }
    );
    addChildComponent(*pagePresets);

    // --- PAGE 1: SYNTHESIS ---
    for (int i = 0; i < 3; ++i) {
        auto& ui = oscUis[static_cast<size_t>(i)];
        ui.engine = std::make_unique<LabeledCombo>(apvts, ParamIDs::oscParam(i, "engine"), "ENGINE");
        ui.wave   = std::make_unique<LabeledCombo>(apvts, ParamIDs::oscParam(i, "wave"), "WAVEFORM");
        ui.sample = std::make_unique<LabeledCombo>(apvts, ParamIDs::oscParam(i, "sample"), "SAMPLE");
        ui.oct    = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "oct"), "OCT");
        ui.semi   = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "semi"), "SEMI");
        ui.fine   = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "fine"), "FINE");
        ui.detune = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "detune"), "DETUNE");
        ui.level  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "level"), "LEVEL", Theme::bloodBright);
        ui.phase  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "phase"), "PHASE");
        ui.unison = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "unison"), "UNISON");
        ui.wtPos  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "wtPos"), "WT/MOD");
        ui.sub    = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "sub"), "SUB");
        ui.noise  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "noise"), "NOISE");
        ui.pan    = std::make_unique<AbyssalKnob>(apvts, ParamIDs::oscParam(i, "pan"), "PAN");
        for (juce::Component* c : std::initializer_list<juce::Component*>{
                                    ui.engine.get(), ui.wave.get(), ui.sample.get(),
                                    ui.oct.get(), ui.semi.get(), ui.fine.get(), ui.detune.get(), ui.level.get(),
                                    ui.phase.get(), ui.unison.get(), ui.wtPos.get(), ui.sub.get(), ui.noise.get(), ui.pan.get() }) {
            pageSynthesis.addAndMakeVisible(*c);
        }
    }

    filterTypeBox = std::make_unique<LabeledCombo>(apvts, ParamIDs::filterType, "FILTER MODEL");
    fltCut      = std::make_unique<AbyssalKnob>(apvts, ParamIDs::filterCutoff, "CUTOFF", Theme::bloodBright);
    fltRes      = std::make_unique<AbyssalKnob>(apvts, ParamIDs::filterRes, "RESONANCE");
    fltDrive    = std::make_unique<AbyssalKnob>(apvts, ParamIDs::filterDrive, "DRIVE");
    fltEnvAmt   = std::make_unique<AbyssalKnob>(apvts, ParamIDs::filterEnvAmt, "ENV AMT");
    fltKeyTrack = std::make_unique<AbyssalKnob>(apvts, ParamIDs::filterKeyTrack, "KEYTRK");
    for (juce::Component* c : std::initializer_list<juce::Component*>{
                                filterTypeBox.get(), fltCut.get(), fltRes.get(), fltDrive.get(), fltEnvAmt.get(), fltKeyTrack.get() })
        pageSynthesis.addAndMakeVisible(*c);

    ampA = std::make_unique<AbyssalKnob>(apvts, ParamIDs::ampAttack, "AMP ATK");
    ampD = std::make_unique<AbyssalKnob>(apvts, ParamIDs::ampDecay, "AMP DEC");
    ampS = std::make_unique<AbyssalKnob>(apvts, ParamIDs::ampSustain, "AMP SUS");
    ampR = std::make_unique<AbyssalKnob>(apvts, ParamIDs::ampRelease, "AMP REL");
    fltA = std::make_unique<AbyssalKnob>(apvts, ParamIDs::fltAttack, "FLT ATK");
    fltD = std::make_unique<AbyssalKnob>(apvts, ParamIDs::fltDecay, "FLT DEC");
    fltS = std::make_unique<AbyssalKnob>(apvts, ParamIDs::fltSustain, "FLT SUS");
    fltR = std::make_unique<AbyssalKnob>(apvts, ParamIDs::fltRelease, "FLT REL");
    pitA = std::make_unique<AbyssalKnob>(apvts, ParamIDs::pitAttack, "PIT ATK");
    pitD = std::make_unique<AbyssalKnob>(apvts, ParamIDs::pitDecay, "PIT DEC");
    pitS = std::make_unique<AbyssalKnob>(apvts, ParamIDs::pitSustain, "PIT SUS");
    pitR = std::make_unique<AbyssalKnob>(apvts, ParamIDs::pitRelease, "PIT REL");
    pitAmt = std::make_unique<AbyssalKnob>(apvts, ParamIDs::pitEnvAmt, "PIT AMT");
    velSensKnob = std::make_unique<AbyssalKnob>(apvts, ParamIDs::velocitySens, "VEL SENS");

    lfo1Shape = std::make_unique<LabeledCombo>(apvts, ParamIDs::lfo1Shape, "LFO 1 SHAPE");
    lfo1Rate  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::lfo1Rate, "LFO1 HZ");
    lfo1Depth = std::make_unique<AbyssalKnob>(apvts, ParamIDs::lfo1Depth, "LFO1 AMT");
    lfo2Shape = std::make_unique<LabeledCombo>(apvts, ParamIDs::lfo2Shape, "LFO 2 SHAPE");
    lfo2Rate  = std::make_unique<AbyssalKnob>(apvts, ParamIDs::lfo2Rate, "LFO2 HZ");
    lfo2Depth = std::make_unique<AbyssalKnob>(apvts, ParamIDs::lfo2Depth, "LFO2 AMT");

    for (juce::Component* c : std::initializer_list<juce::Component*>{
                                ampA.get(), ampD.get(), ampS.get(), ampR.get(),
                                fltA.get(), fltD.get(), fltS.get(), fltR.get(),
                                pitA.get(), pitD.get(), pitS.get(), pitR.get(), pitAmt.get(), velSensKnob.get(),
                                lfo1Shape.get(), lfo1Rate.get(), lfo1Depth.get(),
                                lfo2Shape.get(), lfo2Rate.get(), lfo2Depth.get() })
        pageSynthesis.addAndMakeVisible(*c);

    // --- PAGE 2: MOD MATRIX & EFFECTS ---
    for (int i = 0; i < 8; ++i) {
        auto& ms = modSlots[static_cast<size_t>(i)];
        ms.src = std::make_unique<LabeledCombo>(apvts, ParamIDs::modParam(i, "src"), "SRC " + juce::String(i + 1));
        ms.dst = std::make_unique<LabeledCombo>(apvts, ParamIDs::modParam(i, "dst"), "DEST " + juce::String(i + 1));
        ms.amt = std::make_unique<AbyssalKnob>(apvts, ParamIDs::modParam(i, "amt"), "AMT");
        pageModFx.addAndMakeVisible(*ms.src);
        pageModFx.addAndMakeVisible(*ms.dst);
        pageModFx.addAndMakeVisible(*ms.amt);
    }

    const std::pair<const char*, const char*> fxDefs[] = {
        {ParamIDs::fxDist, "DISTORT"}, {ParamIDs::fxSat, "SATURATE"},
        {ParamIDs::fxChorusMix, "CHORUS"}, {ParamIDs::fxChorusRate, "CH RATE"}, {ParamIDs::fxChorusDepth, "CH DEPTH"},
        {ParamIDs::fxFlangerMix, "FLANGER"}, {ParamIDs::fxFlangerRate, "FL RATE"}, {ParamIDs::fxFlangerFb, "FL FB"},
        {ParamIDs::fxPhaserMix, "PHASER"}, {ParamIDs::fxPhaserRate, "PH RATE"}, {ParamIDs::fxPhaserFb, "PH FB"},
        {ParamIDs::fxShiftMix, "SHIFT MIX"}, {ParamIDs::fxShiftHz, "SHIFT HZ"},
        {ParamIDs::fxDelayMix, "DELAY MIX"}, {ParamIDs::fxDelayTime, "DLY TIME"}, {ParamIDs::fxDelayFb, "DLY FB"},
        {ParamIDs::fxHallMix, "HALL MIX"}, {ParamIDs::fxHallSize, "HALL SIZE"}, {ParamIDs::fxHallDecay, "HALL DEC"},
        {ParamIDs::fxNoiseGen, "NOISE GEN"}, {ParamIDs::fxStereoWidth, "WIDTH"}, {ParamIDs::fxDarkness, "DARK EQ"}
    };
    for (const auto& [pid, lbl] : fxDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl);
        pageModFx.addAndMakeVisible(*k);
        fxKnobs.push_back(std::move(k));
    }
    fxTapeEchoToggle = std::make_unique<LabeledToggle>(apvts, ParamIDs::fxTapeEcho, "TAPE ECHO");
    pageModFx.addAndMakeVisible(*fxTapeEchoToggle);

    // --- PAGE 3: RUINS & TAPE CORRUPTION ---
    const std::pair<const char*, const char*> ruinsDefs[] = {
        {ParamIDs::ruinsAmount, "RUINS AMT"}, {ParamIDs::ruinsMech, "MECH DMG"}, {ParamIDs::ruinsTapeWear, "TAPE WEAR"},
        {ParamIDs::ruinsSigDecay, "SIG DECAY"}, {ParamIDs::ruinsPitchDrift, "PITCH DRFT"}, {ParamIDs::ruinsVolInstab, "VOL INSTAB"},
        {ParamIDs::ruinsFreqLoss, "FREQ LOSS"}, {ParamIDs::ruinsCrackle, "CRACKLE"}, {ParamIDs::ruinsDust, "DUST"},
        {ParamIDs::ruinsStatic, "STATIC"}, {ParamIDs::ruinsAnalogDmg, "ANALOG DMG"}, {ParamIDs::ruinsDigital, "DIG CORRUPT"},
        {ParamIDs::degBitDepth, "BITS (1-16)"}, {ParamIDs::degSRReduce, "SR REDUCE"}, {ParamIDs::degClockInstab, "CLK JITTER"},
        {ParamIDs::degTubeDrive, "TUBE DRV"}, {ParamIDs::degTransDrive, "TRANS DRV"}
    };
    for (const auto& [pid, lbl] : ruinsDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::bloodBright);
        pageRuinsTape.addAndMakeVisible(*k);
        ruinsKnobs.push_back(std::move(k));
    }

    tapeModelBox = std::make_unique<LabeledCombo>(apvts, ParamIDs::tapeModel, "TAPE MODEL");
    pageRuinsTape.addAndMakeVisible(*tapeModelBox);
    const std::pair<const char*, const char*> tapeDefs[] = {
        {ParamIDs::tapeAmount, "TAPE AMT"}, {ParamIDs::tapeSat, "SATURATE"}, {ParamIDs::tapeWow, "WOW"},
        {ParamIDs::tapeFlutter, "FLUTTER"}, {ParamIDs::tapeSpeed, "SPEED"}, {ParamIDs::tapeAge, "TAPE AGE"},
        {ParamIDs::tapeHiss, "HISS"}, {ParamIDs::tapeCrackle, "CRACKLE"}, {ParamIDs::tapeDropouts, "DROPOUTS"},
        {ParamIDs::tapeNoiseFloor, "NOISE FLR"}, {ParamIDs::tapeFreqLoss, "HF LOSS"}, {ParamIDs::tapeHeadBump, "HEAD BUMP"},
        {ParamIDs::tapeStereoInstab, "AZIMUTH"}, {ParamIDs::tapeMagDmg, "MAG DMG"}
    };
    for (const auto& [pid, lbl] : tapeDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::antiqueGold);
        pageRuinsTape.addAndMakeVisible(*k);
        tapeKnobs.push_back(std::move(k));
    }
    tapeStopToggle = std::make_unique<LabeledToggle>(apvts, ParamIDs::tapeStop, "TAPE STOP");
    pageRuinsTape.addAndMakeVisible(*tapeStopToggle);

    // --- PAGE 4: CATHEDRAL & FROST ---
    const std::pair<const char*, const char*> cathDefs[] = {
        {ParamIDs::cathAmount, "CATHEDRAL"}, {ParamIDs::cathSize, "SIZE"}, {ParamIDs::cathTime, "REV TIME"},
        {ParamIDs::cathEarly, "EARLY"}, {ParamIDs::cathLate, "LATE"}, {ParamIDs::cathDiffusion, "DIFFUSION"},
        {ParamIDs::cathDamping, "DAMPING"}, {ParamIDs::cathPreDelay, "PRE-DLY"}, {ParamIDs::cathWidth, "WIDTH"},
        {ParamIDs::cathDistance, "DISTANCE"}, {ParamIDs::cathDarkness, "DARKNESS"}, {ParamIDs::cathLowRes, "STONE RES"},
        {ParamIDs::cathLowCut, "LOW CUT"}, {ParamIDs::cathHighCut, "HIGH CUT"}, {ParamIDs::cathConvMix, "IR CONV"}
    };
    for (const auto& [pid, lbl] : cathDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::antiqueGold);
        pageCathedralFrost.addAndMakeVisible(*k);
        cathKnobs.push_back(std::move(k));
    }
    cathIRBox = std::make_unique<LabeledCombo>(apvts, ParamIDs::cathIR, "CONVOLUTION SPACE");
    cathInfToggle = std::make_unique<LabeledToggle>(apvts, ParamIDs::cathInfinite, "INFINITE SUSTAIN");
    pageCathedralFrost.addAndMakeVisible(*cathIRBox);
    pageCathedralFrost.addAndMakeVisible(*cathInfToggle);

    const std::pair<const char*, const char*> frostDefs[] = {
        {ParamIDs::frostAmount, "FROST AMT"}, {ParamIDs::frostIceRes, "ICE RES"}, {ParamIDs::frostWidth, "FROST WDT"},
        {ParamIDs::frostColdFlt, "COLD FLT"}, {ParamIDs::frostMod, "ICE MOD"}, {ParamIDs::frostAir, "AIR TEX"},
        {ParamIDs::frostDelay, "FROST DLY"}, {ParamIDs::frostCrystal, "CRYSTAL"}, {ParamIDs::frostTemp, "TEMP"},
        {ParamIDs::frostWind, "WIND AMT"}
    };
    for (const auto& [pid, lbl] : frostDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::frostSlate);
        pageCathedralFrost.addAndMakeVisible(*k);
        frostKnobs.push_back(std::move(k));
    }

    // --- PAGE 4B (TAB 4): OLD-SCHOOL AGGRESSIVE KEYBOARD DSP ---
    const std::pair<const char*, const char*> oldSchoolDefs[] = {
        {ParamIDs::osAttackSharp,    "ATTACK SHARP"},
        {ParamIDs::osUpperHarm,      "UPPER HARM"},
        {ParamIDs::osKeyDist,        "KEY DISTORT"},
        {ParamIDs::osPitchInstab,    "PITCH INSTAB"},
        {ParamIDs::osAnalogSat,      "ANALOG SAT"},
        {ParamIDs::osCassetteCrunch, "CASSETTE"},
        {ParamIDs::osTransEmph,      "TRANSIENT"},
        {ParamIDs::osMonoWidth,      "MONO WIDTH"},
        {ParamIDs::osTremDepth,      "TREMOLO"},
        {ParamIDs::osOrganNasal,     "NASALITY"}
    };
    for (const auto& [pid, lbl] : oldSchoolDefs) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::bloodBright);
        pageOldSchool.addAndMakeVisible(*k);
        oldSchoolKnobs.push_back(std::move(k));
    }

    // --- PAGE 5: FORGOTTEN GENERATOR ---
    auto& gp = processor.getGenParams();
    auto addGenSlider = [&](const juce::String& lbl, float& target) {
        auto s = std::make_unique<LocalSliderControl>(lbl, target, [&target](float v) { target = v; });
        pageForgottenGen.addAndMakeVisible(*s);
        genSliders.push_back(std::move(s));
    };
    addGenSlider("DARKNESS",     gp.darkness);
    addGenSlider("MELANCHOLY",   gp.melancholy);
    addGenSlider("ANCIENT",      gp.ancient);
    addGenSlider("DEGRADATION",  gp.degradation);
    addGenSlider("DISSONANCE",   gp.dissonance);
    addGenSlider("ATMOSPHERE",   gp.atmosphere);
    addGenSlider("DENSITY",      gp.density);
    addGenSlider("INSTABILITY",  gp.instability);
    addGenSlider("COLDNESS",     gp.coldness);
    addGenSlider("REVERB DEPTH", gp.reverbDepth);

    genModeBox.addItemList({
        "Dark Drone", "Medieval Keys", "Haunted Organ", "Ancient Synth", "Frozen Atmosphere",
        "Damaged Tape", "Black Ambient", "Dungeon Exploration", "Forgotten Cathedral", "Experimental Darkness"
    }, 1);
    genModeBox.setSelectedItemIndex(static_cast<int>(gp.mode), juce::dontSendNotification);
    genModeBox.onChange = [this]() {
        processor.getGenParams().mode = static_cast<ForgottenGenMode>(genModeBox.getSelectedItemIndex());
    };
    pageForgottenGen.addAndMakeVisible(genModeBox);

    genStrengthBox.addItemList({ "SUBTLE (Variation)", "DEEP (New Sound)", "CHAOS (Extreme)" }, 1);
    genStrengthBox.setSelectedItemIndex(static_cast<int>(gp.strength), juce::dontSendNotification);
    genStrengthBox.onChange = [this]() {
        processor.getGenParams().strength = static_cast<GenStrength>(genStrengthBox.getSelectedItemIndex());
    };
    pageForgottenGen.addAndMakeVisible(genStrengthBox);

    genBtn.setButtonText("GENERATE");
    regenBtn.setButtonText("REGENERATE");
    undoGenBtn.setButtonText("UNDO");
    saveGenBtn.setButtonText("SAVE GENERATED");
    rndOscBtn.setButtonText("RND OSC");
    rndFltEnvBtn.setButtonText("RND FLT/ENV");
    rndDegBtn.setButtonText("RND DEGRAD");
    rndAtmoBtn.setButtonText("RND ATMOS");

    genBtn.onClick      = [this]() { processor.runForgottenGenerator(GenSection::All); };
    regenBtn.onClick    = [this]() { processor.runForgottenGenerator(GenSection::All); };
    undoGenBtn.onClick  = [this]() { processor.undoForgottenGenerator(); };
    saveGenBtn.onClick  = [this]() { openSavePresetDialog(); };
    rndOscBtn.onClick   = [this]() { processor.runForgottenGenerator(GenSection::Oscillators); };
    rndFltEnvBtn.onClick= [this]() { processor.runForgottenGenerator(GenSection::FilterAndEnv); };
    rndDegBtn.onClick   = [this]() { processor.runForgottenGenerator(GenSection::Degradation); };
    rndAtmoBtn.onClick  = [this]() { processor.runForgottenGenerator(GenSection::Atmosphere); };

    for (auto* b : { &genBtn, &regenBtn, &undoGenBtn, &saveGenBtn, &rndOscBtn, &rndFltEnvBtn, &rndDegBtn, &rndAtmoBtn })
        pageForgottenGen.addAndMakeVisible(*b);

    auto& locks = processor.getParamLocks();
    auto setupLock = [&](juce::ToggleButton& tb, const char* txt, bool& flag) {
        tb.setButtonText(txt);
        tb.setToggleState(flag, juce::dontSendNotification);
        tb.onClick = [&tb, &flag]() { flag = tb.getToggleState(); };
        pageForgottenGen.addAndMakeVisible(tb);
    };
    setupLock(lockOscBtn,   "Lock Osc",        locks.lockOscillators);
    setupLock(lockFltBtn,   "Lock Filter",     locks.lockFilter);
    setupLock(lockEnvBtn,   "Lock Envelopes",  locks.lockEnvelopes);
    setupLock(lockModBtn,   "Lock Mod",        locks.lockModulation);
    setupLock(lockRuinsBtn, "Lock Ruins",      locks.lockRuins);
    setupLock(lockCathBtn,  "Lock Cathedral",  locks.lockCathedral);
    setupLock(lockTapeBtn,  "Lock Tape",       locks.lockTape);
    setupLock(lockFrostBtn, "Lock Frost",      locks.lockFrost);
    setupLock(lockFxBtn,    "Lock Effects",    locks.lockEffects);

    // --- PERSISTENT BOTTOM: 10 DUNGEON MACROS + 5 MASTER ATMOSPHERE MACROS ---
    const std::pair<const char*, const char*> dMacros[10] = {
        {ParamIDs::macroDarkness, "DARKNESS"}, {ParamIDs::macroDecay, "DECAY"},
        {ParamIDs::macroRuins, "RUINS"},       {ParamIDs::macroFrost, "FROST"},
        {ParamIDs::macroDepth, "DEPTH"},       {ParamIDs::macroAncient, "ANCIENT"},
        {ParamIDs::macroDrone, "DRONE"},       {ParamIDs::macroInstab, "INSTABILITY"},
        {ParamIDs::macroDust, "DUST"},         {ParamIDs::macroVoid, "VOID"}
    };
    for (const auto& [pid, lbl] : dMacros) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, Theme::antiqueGold);
        addAndMakeVisible(*k);
        dungeonMacroKnobs.push_back(std::move(k));
    }

    const std::tuple<const char*, const char*, juce::Colour> mAtmos[5] = {
        {ParamIDs::masterRuins,     "RUINS",     Theme::bloodBright},
        {ParamIDs::masterCathedral, "CATHEDRAL", Theme::antiqueGold},
        {ParamIDs::masterTape,      "TAPE CORR", Theme::tarnishedGold},
        {ParamIDs::masterFrost,     "FROST",     Theme::frostSlate},
        {ParamIDs::masterForgotten, "FORGOTTEN", Theme::ivory}
    };
    for (const auto& [pid, lbl, col] : mAtmos) {
        auto k = std::make_unique<AbyssalKnob>(apvts, pid, lbl, col);
        addAndMakeVisible(*k);
        masterAtmoKnobs.push_back(std::move(k));
    }

    addAndMakeVisible(midiKeyboard);

    switchTab(0);
    refreshPresetHeader();

    setResizable(true, true);
    setResizeLimits(1060, 700, 1920, 1280);
    setSize(1240, 820);
    resized();

    startTimerHz(24);
}

AbyssalAudioProcessorEditor::~AbyssalAudioProcessorEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void AbyssalAudioProcessorEditor::switchTab(int idx) {
    activeTab = std::clamp(idx, 0, 6);
    for (int i = 0; i < 7; ++i) {
        tabButtons[static_cast<size_t>(i)].setToggleState(i == activeTab, juce::dontSendNotification);
    }
    pageSynthesis.setVisible(activeTab == 0);
    pageModFx.setVisible(activeTab == 1);
    pageRuinsTape.setVisible(activeTab == 2);
    pageCathedralFrost.setVisible(activeTab == 3);
    pageOldSchool.setVisible(activeTab == 4);
    pageForgottenGen.setVisible(activeTab == 5);
    if (pagePresets) pagePresets->setVisible(activeTab == 6);
    repaint();
}

void AbyssalAudioProcessorEditor::refreshPresetHeader() {
    const auto& p = processor.getPresetManager().getCurrentPreset();
    presetTitleBtn.setButtonText(juce::String(p.category).toUpperCase() + "  ::  " + juce::String(p.name));
    favStarBtn.setToggleState(p.isFavorite, juce::dontSendNotification);
}

void AbyssalAudioProcessorEditor::openSavePresetDialog() {
    auto* aw = new juce::AlertWindow("Save Custom DUNGEON MASTER Preset", "Enter a name for your dark creation:", juce::MessageBoxIconType::NoIcon);
    aw->addTextEditor("name", "My Dungeon Patch", "Preset Name:");
    aw->addTextEditor("desc", "Custom dark atmosphere", "Description:");
    aw->addButton("Save", 1, juce::KeyPress(juce::KeyPress::returnKey));
    aw->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));
    aw->enterModalState(true, juce::ModalCallbackFunction::create([this, aw](int res) {
        if (res == 1) {
            auto name = aw->getTextEditorContents("name").trim();
            auto desc = aw->getTextEditorContents("desc").trim();
            if (name.isNotEmpty()) {
                int irIdx = static_cast<int>(processor.getParamCache().cathIR ? processor.getParamCache().cathIR->load() : 0.0f);
                processor.getPresetManager().saveUserPreset(name, desc, processor.getParamCache().readState(), irIdx);
                refreshPresetHeader();
                if (pagePresets) pagePresets->refreshFilter();
            }
        }
        delete aw;
    }));
}

void AbyssalAudioProcessorEditor::timerCallback() {
    meter.setValues(processor.getOutputLevelL(), processor.getOutputLevelR(), processor.getActiveVoices());
}

void AbyssalAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(Theme::abyssBlack);

    if (cathedralBg.isValid()) {
        g.setOpacity(0.58f);
        g.drawImage(cathedralBg, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
        g.setOpacity(1.0f);
    }

    // Top bar obsidian overlay (translucent so background arches remain visible)
    auto topBar = getLocalBounds().removeFromTop(66);
    g.setColour(Theme::obsidian.withAlpha(0.70f));
    g.fillRect(topBar);
    g.setColour(Theme::ironBorder);
    g.drawLine(0.0f, static_cast<float>(topBar.getBottom()), static_cast<float>(getWidth()), static_cast<float>(topBar.getBottom()), 1.5f);

    // Logo
    g.setColour(Theme::antiqueGold);
    g.setFont(juce::Font(juce::FontOptions("Georgia", 21.0f, juce::Font::bold)));
    g.drawText("DUNGEON MASTER", 14, 9, 224, 28, juce::Justification::centredLeft, false);
    g.setColour(Theme::bloodBright);
    g.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
    g.drawText("DARK DUNGEON SYNTHESIZER", 15, 38, 224, 18, juce::Justification::centredLeft, false);

    // Sub-panel frames inside active tab
    auto area = getLocalBounds();
    area.removeFromTop(100);
    area.removeFromBottom(164);
    auto center = area.reduced(8, 4);

    if (activeTab == 0) {
        int colW = center.getWidth() * 223 / 1000;
        for (int i = 0; i < 3; ++i) {
            auto r = juce::Rectangle<int>(center.getX() + i * colW, center.getY(), colW - 4, center.getHeight());
            AbyssalLookAndFeel::drawGothicPanel(g, r, "OSCILLATOR " + juce::String(i + 1));
        }
        auto rRight = juce::Rectangle<int>(center.getX() + 3 * colW, center.getY(), center.getWidth() - 3 * colW, center.getHeight());
        auto rFlt = rRight.removeFromTop(rRight.getHeight() * 48 / 100);
        AbyssalLookAndFeel::drawGothicPanel(g, rFlt, "FILTER & LFOs", Theme::bloodBright);
        AbyssalLookAndFeel::drawGothicPanel(g, rRight.withTrimmedTop(4), "ENVELOPES (AMP / FLT / PIT)");
    } else if (activeTab == 1) {
        auto left = center.removeFromLeft(center.getWidth() * 38 / 100);
        AbyssalLookAndFeel::drawGothicPanel(g, left.withTrimmedRight(4), "MODULATION MATRIX (8 SLOTS)");
        AbyssalLookAndFeel::drawGothicPanel(g, center.withTrimmedLeft(2), "EFFECTS RACK (CHORUS / FLANGER / PHASER / SHIFT / ECHO / HALL)", Theme::bloodBright);
    } else if (activeTab == 2) {
        auto left = center.removeFromLeft(center.getWidth() / 2);
        AbyssalLookAndFeel::drawGothicPanel(g, left.withTrimmedRight(4), "RUINS ENGINE & DIGITAL/ANALOG DEGRADATION", Theme::bloodBright);
        AbyssalLookAndFeel::drawGothicPanel(g, center.withTrimmedLeft(4), "TAPE CORRUPTION ENGINE (3 VINTAGE MODELS)");
    } else if (activeTab == 3) {
        auto left = center.removeFromLeft(center.getWidth() * 58 / 100);
        AbyssalLookAndFeel::drawGothicPanel(g, left.withTrimmedRight(4), "CATHEDRAL ENGINE & CONVOLUTION SPACE");
        AbyssalLookAndFeel::drawGothicPanel(g, center.withTrimmedLeft(4), "FROST ENGINE (BLEAK GLACIAL TEXTURES)", Theme::frostSlate);
    } else if (activeTab == 4) {
        AbyssalLookAndFeel::drawGothicPanel(g, center, juce::String::fromUTF8("OLD-SCHOOL KEYBOARD DSP — AGGRESSIVE 1990s LAMENTATION / FAERHAAVEN ENGINE"), Theme::bloodBright);
    } else if (activeTab == 5) {
        AbyssalLookAndFeel::drawGothicPanel(g, center, juce::String::fromUTF8("FORGOTTEN GENERATOR — INTELLIGENT DARK PRESET SYSTEM"), Theme::bloodBright);
    }

    // Bottom macro frames
    auto bot = getLocalBounds().removeFromBottom(164);
    bot.removeFromBottom(50); // keyboard
    auto macroRow = bot.reduced(8, 2);
    auto leftMacros = macroRow.removeFromLeft(macroRow.getWidth() * 64 / 100);
    AbyssalLookAndFeel::drawGothicPanel(g, leftMacros.withTrimmedRight(4), "DUNGEON SYNTH MACROS");
    AbyssalLookAndFeel::drawGothicPanel(g, macroRow.withTrimmedLeft(4), "MASTER ATMOSPHERE ENGINES", Theme::bloodBright);
}

void AbyssalAudioProcessorEditor::resized() {
    if (!synthModeBox || !playModeBox || !glideKnob || !masterVolKnob || !pagePresets || masterAtmoKnobs.size() < 5)
        return;

    auto bounds = getLocalBounds();

    // Top Bar (66px)
    auto top = bounds.removeFromTop(66).reduced(8, 4);
    top.removeFromLeft(236); // Logo space
    synthModeBox->setBounds(top.removeFromLeft(134).reduced(2));
    playModeBox->setBounds(top.removeFromLeft(86).reduced(2));
    glideKnob->setBounds(top.removeFromLeft(56));
    top.removeFromLeft(4);

    auto rightTop = top.removeFromRight(210);
    masterVolKnob->setBounds(rightTop.removeFromLeft(60));
    meter.setBounds(rightTop.reduced(4, 2));

    // Preset controls in remaining top area (right buttons allocated first so none clip)
    auto pBar = top.reduced(2, 6);
    prevPresetBtn.setBounds(pBar.removeFromLeft(26));
    savePresetBtn.setBounds(pBar.removeFromRight(48));
    copyAbBtn.setBounds(pBar.removeFromRight(46));
    abBtn.setBounds(pBar.removeFromRight(44));
    favStarBtn.setBounds(pBar.removeFromRight(26));
    nextPresetBtn.setBounds(pBar.removeFromRight(26));
    presetTitleBtn.setBounds(pBar);

    // Tab bar (32px)
    auto tabRow = bounds.removeFromTop(32).reduced(8, 3);
    int tw = tabRow.getWidth() / 7;
    for (int i = 0; i < 7; ++i) {
        tabButtons[static_cast<size_t>(i)].setBounds(tabRow.removeFromLeft(tw).reduced(2, 0));
    }

    // Bottom keyboard (50px) + Macros (114px)
    midiKeyboard.setBounds(bounds.removeFromBottom(50).reduced(8, 2));
    auto macroRow = bounds.removeFromBottom(114).reduced(8, 2);
    auto leftMacros = macroRow.removeFromLeft(macroRow.getWidth() * 64 / 100).reduced(4);
    leftMacros.removeFromTop(22);
    int mw = leftMacros.getWidth() / 10;
    for (auto& k : dungeonMacroKnobs) k->setBounds(leftMacros.removeFromLeft(mw).reduced(1));

    auto rightMacros = macroRow.reduced(4);
    rightMacros.removeFromTop(22);
    int amw = rightMacros.getWidth() / 5;
    for (auto& k : masterAtmoKnobs) k->setBounds(rightMacros.removeFromLeft(amw).reduced(1));

    // Center Workspace
    auto center = bounds.reduced(8, 4);
    pageSynthesis.setBounds(center);
    pageModFx.setBounds(center);
    pageRuinsTape.setBounds(center);
    pageCathedralFrost.setBounds(center);
    pageOldSchool.setBounds(center);
    pageForgottenGen.setBounds(center);
    if (pagePresets) pagePresets->setBounds(center);

    // Layout Helper Grid
    auto layoutKnobGrid = [](juce::Rectangle<int> area, std::initializer_list<juce::Component*> items, int cols, int rows) {
        int cw = area.getWidth() / cols;
        int rh = area.getHeight() / rows;
        int idx = 0;
        for (auto* c : items) {
            int r = idx / cols;
            int col = idx % cols;
            c->setBounds(area.getX() + col * cw, area.getY() + r * rh, cw, rh);
            ++idx;
        }
    };

    // --- Layout Page 1: Synthesis ---
    {
        auto c = pageSynthesis.getLocalBounds();
        int colW = c.getWidth() * 223 / 1000;
        for (int i = 0; i < 3; ++i) {
            auto r = juce::Rectangle<int>(i * colW, 0, colW - 4, c.getHeight()).reduced(6);
            r.removeFromTop(22);
            auto combos = r.removeFromTop(40);
            int cw = combos.getWidth() / 3;
            oscUis[static_cast<size_t>(i)].engine->setBounds(combos.removeFromLeft(cw));
            oscUis[static_cast<size_t>(i)].wave->setBounds(combos.removeFromLeft(cw));
            oscUis[static_cast<size_t>(i)].sample->setBounds(combos);
            r.removeFromTop(4);
            layoutKnobGrid(r, {
                oscUis[i].level.get(), oscUis[i].oct.get(), oscUis[i].semi.get(),
                oscUis[i].fine.get(), oscUis[i].detune.get(), oscUis[i].unison.get(),
                oscUis[i].wtPos.get(), oscUis[i].phase.get(), oscUis[i].sub.get(),
                oscUis[i].noise.get(), oscUis[i].pan.get()
            }, 3, 4);
        }

        auto right = juce::Rectangle<int>(3 * colW, 0, c.getWidth() - 3 * colW, c.getHeight());
        auto fltArea = right.removeFromTop(right.getHeight() * 48 / 100).reduced(6);
        fltArea.removeFromTop(22);
        auto fltTop = fltArea.removeFromTop(38);
        int fcw = fltTop.getWidth() / 3;
        filterTypeBox->setBounds(fltTop.removeFromLeft(fcw));
        lfo1Shape->setBounds(fltTop.removeFromLeft(fcw));
        lfo2Shape->setBounds(fltTop);
        layoutKnobGrid(fltArea, {
            fltCut.get(), fltRes.get(), fltDrive.get(), fltEnvAmt.get(), fltKeyTrack.get(),
            lfo1Rate.get(), lfo1Depth.get(), lfo2Rate.get(), lfo2Depth.get()
        }, 5, 2);

        auto envArea = right.reduced(6);
        envArea.removeFromTop(24);
        layoutKnobGrid(envArea, {
            ampA.get(), ampD.get(), ampS.get(), ampR.get(), pitAmt.get(),
            fltA.get(), fltD.get(), fltS.get(), fltR.get(), velSensKnob.get(),
            pitA.get(), pitD.get(), pitS.get(), pitR.get()
        }, 5, 3);
    }

    // --- Layout Page 2: Mod & FX ---
    {
        auto c = pageModFx.getLocalBounds();
        auto left = c.removeFromLeft(c.getWidth() * 38 / 100).reduced(8);
        left.removeFromTop(22);
        int slotH = left.getHeight() / 8;
        for (int i = 0; i < 8; ++i) {
            auto row = left.removeFromTop(slotH).reduced(0, 1);
            modSlots[i].amt->setBounds(row.removeFromRight(64));
            modSlots[i].src->setBounds(row.removeFromLeft(row.getWidth() / 2));
            modSlots[i].dst->setBounds(row);
        }

        auto right = c.reduced(8);
        right.removeFromTop(22);
        auto toggleRow = right.removeFromBottom(26);
        fxTapeEchoToggle->setBounds(toggleRow.removeFromLeft(130));
        int cols = 6, rows = 4;
        int cw = right.getWidth() / cols, rh = right.getHeight() / rows;
        for (size_t i = 0; i < fxKnobs.size(); ++i) {
            int r = static_cast<int>(i) / cols;
            int col = static_cast<int>(i) % cols;
            fxKnobs[i]->setBounds(right.getX() + col * cw, right.getY() + r * rh, cw, rh);
        }
    }

    // --- Layout Page 3: Ruins & Tape ---
    {
        auto c = pageRuinsTape.getLocalBounds();
        auto left = c.removeFromLeft(c.getWidth() / 2).reduced(8);
        left.removeFromTop(22);
        int cols = 6, rows = 3;
        int cw = left.getWidth() / cols, rh = left.getHeight() / rows;
        for (size_t i = 0; i < ruinsKnobs.size(); ++i) {
            int r = static_cast<int>(i) / cols, col = static_cast<int>(i) % cols;
            ruinsKnobs[i]->setBounds(left.getX() + col * cw, left.getY() + r * rh, cw, rh);
        }

        auto right = c.reduced(8);
        right.removeFromTop(22);
        auto topTape = right.removeFromTop(40);
        tapeModelBox->setBounds(topTape.removeFromLeft(200));
        topTape.removeFromLeft(12);
        tapeStopToggle->setBounds(topTape.removeFromLeft(120));
        int tcols = 5, trows = 3;
        int tcw = right.getWidth() / tcols, trh = right.getHeight() / trows;
        for (size_t i = 0; i < tapeKnobs.size(); ++i) {
            int r = static_cast<int>(i) / tcols, col = static_cast<int>(i) % tcols;
            tapeKnobs[i]->setBounds(right.getX() + col * tcw, right.getY() + r * trh, tcw, trh);
        }
    }

    // --- Layout Page 4: Cathedral & Frost ---
    {
        auto c = pageCathedralFrost.getLocalBounds();
        auto left = c.removeFromLeft(c.getWidth() * 58 / 100).reduced(8);
        left.removeFromTop(22);
        auto topCath = left.removeFromTop(40);
        cathIRBox->setBounds(topCath.removeFromLeft(220));
        topCath.removeFromLeft(12);
        cathInfToggle->setBounds(topCath.removeFromLeft(160));
        int cols = 5, rows = 3;
        int cw = left.getWidth() / cols, rh = left.getHeight() / rows;
        for (size_t i = 0; i < cathKnobs.size(); ++i) {
            int r = static_cast<int>(i) / cols, col = static_cast<int>(i) % cols;
            cathKnobs[i]->setBounds(left.getX() + col * cw, left.getY() + r * rh, cw, rh);
        }

        auto right = c.reduced(8);
        right.removeFromTop(22);
        int fcols = 4, frows = 3;
        int fcw = right.getWidth() / fcols, frh = right.getHeight() / frows;
        for (size_t i = 0; i < frostKnobs.size(); ++i) {
            int r = static_cast<int>(i) / fcols, col = static_cast<int>(i) % fcols;
            frostKnobs[i]->setBounds(right.getX() + col * fcw, right.getY() + r * frh, fcw, frh);
        }
    }

    // --- Layout Page 4B: Old-School Keyboard DSP ---
    {
        auto c = pageOldSchool.getLocalBounds().reduced(16);
        c.removeFromTop(30);
        int cols = 5, rows = 2;
        int cw = c.getWidth() / cols;
        int rh = c.getHeight() / rows;
        for (size_t i = 0; i < oldSchoolKnobs.size(); ++i) {
            int r = static_cast<int>(i) / cols, col = static_cast<int>(i) % cols;
            oldSchoolKnobs[i]->setBounds(c.getX() + col * cw, c.getY() + r * rh, cw, rh);
        }
    }

    // --- Layout Page 5: Forgotten Generator ---
    {
        auto c = pageForgottenGen.getLocalBounds().reduced(12);
        c.removeFromTop(22);
        auto left = c.removeFromLeft(c.getWidth() * 48 / 100);
        int sh = left.getHeight() / 10;
        for (auto& s : genSliders) s->setBounds(left.removeFromTop(sh).reduced(4, 2));

        c.removeFromLeft(16);
        auto modeRow = c.removeFromTop(30);
        genModeBox.setBounds(modeRow.removeFromLeft(modeRow.getWidth() / 2).reduced(2));
        genStrengthBox.setBounds(modeRow.reduced(2));
        c.removeFromTop(10);

        auto actRow = c.removeFromTop(38);
        int bw = actRow.getWidth() / 4;
        genBtn.setBounds(actRow.removeFromLeft(bw).reduced(3));
        regenBtn.setBounds(actRow.removeFromLeft(bw).reduced(3));
        undoGenBtn.setBounds(actRow.removeFromLeft(bw).reduced(3));
        saveGenBtn.setBounds(actRow.reduced(3));
        c.removeFromTop(10);

        auto secRow = c.removeFromTop(32);
        int sbw = secRow.getWidth() / 4;
        rndOscBtn.setBounds(secRow.removeFromLeft(sbw).reduced(3));
        rndFltEnvBtn.setBounds(secRow.removeFromLeft(sbw).reduced(3));
        rndDegBtn.setBounds(secRow.removeFromLeft(sbw).reduced(3));
        rndAtmoBtn.setBounds(secRow.reduced(3));
        c.removeFromTop(14);

        juce::ToggleButton* locks[] = { &lockOscBtn, &lockFltBtn, &lockEnvBtn, &lockModBtn, &lockRuinsBtn,
                                        &lockCathBtn, &lockTapeBtn, &lockFrostBtn, &lockFxBtn };
        int lcols = 3, lrows = 3;
        int lcw = c.getWidth() / lcols, lrh = std::min(34, c.getHeight() / lrows);
        for (int i = 0; i < 9; ++i) {
            locks[i]->setBounds(c.getX() + (i % lcols) * lcw, c.getY() + (i / lcols) * lrh, lcw, lrh);
        }
    }
}

} // namespace abyssal
