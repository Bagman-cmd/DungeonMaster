#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/AbyssalSynth.h"
#include "DSP/ForgottenGenerator.h"
#include "Parameters/AbyssalParameters.h"
#include "Presets/PresetManager.h"
#include <atomic>
#include <array>

namespace abyssal {

class AbyssalAudioProcessor : public juce::AudioProcessor {
public:
    AbyssalAudioProcessor();
    ~AbyssalAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() noexcept { return apvts; }
    PresetManager& getPresetManager() noexcept { return presetManager; }
    ForgottenGenerator& getForgottenGenerator() noexcept { return forgottenGen; }
    juce::MidiKeyboardState& getKeyboardState() noexcept { return keyboardState; }
    AbyssalSynth& getSynth() noexcept { return synth; }

    ForgottenGenParams& getGenParams() noexcept { return genParams; }
    ParameterLocks& getParamLocks() noexcept { return paramLocks; }
    const ParameterCache& getParamCache() const noexcept { return paramCache; }

    float getOutputLevelL() const noexcept { return outputPeakL.load(std::memory_order_relaxed); }
    float getOutputLevelR() const noexcept { return outputPeakR.load(std::memory_order_relaxed); }
    int getActiveVoices() const noexcept { return activeVoiceCount.load(std::memory_order_relaxed); }

    void runForgottenGenerator(GenSection section = GenSection::All);
    void undoForgottenGenerator();

private:
    juce::AudioProcessorValueTreeState apvts;
    ParameterCache paramCache;
    AbyssalSynth synth;
    PresetManager presetManager;
    ForgottenGenerator forgottenGen;
    ForgottenGenParams genParams;
    ParameterLocks paramLocks;
    juce::MidiKeyboardState keyboardState;

    // 3 pre-loaded Convolution Reverbs for Cathedral IR Spaces (zero audio-thread allocations)
    std::array<juce::dsp::Convolution, 3> cathedralConvs;
    juce::AudioBuffer<float> convScratch;

    std::atomic<float> outputPeakL{ 0.0f };
    std::atomic<float> outputPeakR{ 0.0f };
    std::atomic<int> activeVoiceCount{ 0 };

    void loadEmbeddedSamples();
    void loadEmbeddedIRs(double sampleRate, int samplesPerBlock);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AbyssalAudioProcessor)
};

} // namespace abyssal
