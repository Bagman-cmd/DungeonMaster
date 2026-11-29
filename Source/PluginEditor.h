#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "UI/AbyssalLookAndFeel.h"
#include "UI/AbyssalComponents.h"
#include <memory>
#include <vector>

namespace abyssal {

class AbyssalAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit AbyssalAudioProcessorEditor(AbyssalAudioProcessor&);
    ~AbyssalAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void switchTab(int idx);
    AbyssalKeyboardComponent& getMidiKeyboard() noexcept { return midiKeyboard; }

private:
    void timerCallback() override;
    void refreshPresetHeader();
    void openSavePresetDialog();

    AbyssalAudioProcessor& processor;
    AbyssalLookAndFeel lnf;
    juce::Image cathedralBg;

    // Top Bar
    std::unique_ptr<LabeledCombo> synthModeBox, playModeBox;
    std::unique_ptr<AbyssalKnob> glideKnob, masterVolKnob;
    juce::TextButton prevPresetBtn, nextPresetBtn, presetTitleBtn, favStarBtn, abBtn, copyAbBtn, savePresetBtn;
    StereoMeter meter;

    // Navigation Tabs
    std::array<juce::TextButton, 7> tabButtons;
    int activeTab = 0;

    // Page Containers
    juce::Component pageSynthesis, pageModFx, pageRuinsTape, pageCathedralFrost, pageOldSchool, pageForgottenGen;
    std::unique_ptr<PresetVaultPanel> pagePresets;

    // Synthesis Page: 3 Oscillators + Filter + Envelopes + LFOs
    struct OscUi {
        std::unique_ptr<LabeledCombo> engine, wave, sample;
        std::unique_ptr<AbyssalKnob> oct, semi, fine, detune, level, phase, unison, wtPos, sub, noise, pan;
    };
    std::array<OscUi, 3> oscUis;

    std::unique_ptr<LabeledCombo> filterTypeBox;
    std::unique_ptr<AbyssalKnob> fltCut, fltRes, fltDrive, fltEnvAmt, fltKeyTrack;
    std::unique_ptr<AbyssalKnob> ampA, ampD, ampS, ampR;
    std::unique_ptr<AbyssalKnob> fltA, fltD, fltS, fltR;
    std::unique_ptr<AbyssalKnob> pitA, pitD, pitS, pitR, pitAmt, velSensKnob;
    std::unique_ptr<LabeledCombo> lfo1Shape, lfo2Shape;
    std::unique_ptr<AbyssalKnob> lfo1Rate, lfo1Depth, lfo2Rate, lfo2Depth;

    // Mod Matrix & Effects Page
    struct ModSlotUi {
        std::unique_ptr<LabeledCombo> src, dst;
        std::unique_ptr<AbyssalKnob> amt;
    };
    std::array<ModSlotUi, 8> modSlots;
    std::vector<std::unique_ptr<AbyssalKnob>> fxKnobs;
    std::unique_ptr<LabeledToggle> fxTapeEchoToggle;

    // Ruins & Tape Page
    std::vector<std::unique_ptr<AbyssalKnob>> ruinsKnobs;
    std::unique_ptr<LabeledCombo> tapeModelBox;
    std::vector<std::unique_ptr<AbyssalKnob>> tapeKnobs;
    std::unique_ptr<LabeledToggle> tapeStopToggle;

    // Cathedral & Frost Page
    std::vector<std::unique_ptr<AbyssalKnob>> cathKnobs;
    std::unique_ptr<LabeledCombo> cathIRBox;
    std::unique_ptr<LabeledToggle> cathInfToggle;
    std::vector<std::unique_ptr<AbyssalKnob>> frostKnobs;

    // Old-School Aggressive Keyboard Page
    std::vector<std::unique_ptr<AbyssalKnob>> oldSchoolKnobs;

    // Forgotten Generator Page
    std::vector<std::unique_ptr<LocalSliderControl>> genSliders;
    juce::ComboBox genModeBox, genStrengthBox;
    juce::TextButton genBtn, regenBtn, undoGenBtn, saveGenBtn;
    juce::TextButton rndOscBtn, rndFltEnvBtn, rndDegBtn, rndAtmoBtn;
    juce::ToggleButton lockOscBtn, lockFltBtn, lockEnvBtn, lockModBtn, lockRuinsBtn, lockCathBtn, lockTapeBtn, lockFrostBtn, lockFxBtn;

    // Persistent Bottom Section: 10 Dungeon Macros + 5 Master Atmosphere Macros + MIDI Keyboard
    std::vector<std::unique_ptr<AbyssalKnob>> dungeonMacroKnobs;
    std::vector<std::unique_ptr<AbyssalKnob>> masterAtmoKnobs;
    AbyssalKeyboardComponent midiKeyboard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AbyssalAudioProcessorEditor)
};

} // namespace abyssal
