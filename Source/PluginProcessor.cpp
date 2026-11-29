#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "BinaryData.h"

namespace abyssal {

AbyssalAudioProcessor::AbyssalAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "ABYSSAL_STATE", createParameterLayout()),
      presetManager(apvts) {
    paramCache.bind(apvts);
    loadEmbeddedSamples();
    presetManager.loadPreset(0);
}

void AbyssalAudioProcessor::loadEmbeddedSamples() {
    auto& lib = synth.getSampleLibrary();
    struct SampleRes { int slot; const char* data; int size; };
    const SampleRes res[20] = {
        { SampleLibrary::MedievalBells,           BinaryData::_01_medieval_bells_wav,           BinaryData::_01_medieval_bells_wavSize },
        { SampleLibrary::ChurchOrgan,             BinaryData::_02_church_organ_wav,             BinaryData::_02_church_organ_wavSize },
        { SampleLibrary::Harpsichord,             BinaryData::_03_harpsichord_wav,              BinaryData::_03_harpsichord_wavSize },
        { SampleLibrary::AncientPiano,            BinaryData::_04_ancient_piano_wav,            BinaryData::_04_ancient_piano_wavSize },
        { SampleLibrary::ChoirTextures,           BinaryData::_05_choir_textures_wav,           BinaryData::_05_choir_textures_wavSize },
        { SampleLibrary::Wind,                    BinaryData::_06_wind_wav,                     BinaryData::_06_wind_wavSize },
        { SampleLibrary::Thunder,                 BinaryData::_07_thunder_wav,                  BinaryData::_07_thunder_wavSize },
        { SampleLibrary::Rain,                    BinaryData::_08_rain_wav,                     BinaryData::_08_rain_wavSize },
        { SampleLibrary::Fire,                    BinaryData::_09_fire_wav,                     BinaryData::_09_fire_wavSize },
        { SampleLibrary::StoneAmbience,           BinaryData::_10_stone_ambience_wav,           BinaryData::_10_stone_ambience_wavSize },
        { SampleLibrary::MetallicImpacts,         BinaryData::_11_metallic_impacts_wav,         BinaryData::_11_metallic_impacts_wavSize },
        { SampleLibrary::DistantDrones,           BinaryData::_12_distant_drones_wav,           BinaryData::_12_distant_drones_wavSize },
        { SampleLibrary::CreakingDoors,           BinaryData::_13_creaking_doors_wav,           BinaryData::_13_creaking_doors_wavSize },
        { SampleLibrary::DarkAtmosphericTextures, BinaryData::_14_dark_atmospheric_textures_wav,BinaryData::_14_dark_atmospheric_textures_wavSize },
        { SampleLibrary::MedievalLute,            BinaryData::_15_medieval_lute_wav,            BinaryData::_15_medieval_lute_wavSize },
        { SampleLibrary::AncientHarp,             BinaryData::_16_ancient_harp_wav,             BinaryData::_16_ancient_harp_wavSize },
        { SampleLibrary::WoodenRecorder,          BinaryData::_17_wooden_recorder_wav,          BinaryData::_17_wooden_recorder_wavSize },
        { SampleLibrary::Harmonium,               BinaryData::_18_harmonium_wav,                BinaryData::_18_harmonium_wavSize },
        { SampleLibrary::DulcimerPsaltery,        BinaryData::_19_dulcimer_psaltery_wav,        BinaryData::_19_dulcimer_psaltery_wavSize },
        { SampleLibrary::HurdyGurdy,              BinaryData::_20_hurdy_gurdy_wav,              BinaryData::_20_hurdy_gurdy_wavSize }
    };
    for (const auto& r : res) {
        lib.loadWavFromMemory(r.slot, r.data, static_cast<size_t>(r.size));
    }
}

void AbyssalAudioProcessor::loadEmbeddedIRs(double sampleRate, int samplesPerBlock) {
    juce::dsp::ProcessSpec spec{ sampleRate, static_cast<juce::uint32>(std::max(1, samplesPerBlock)), 2 };
    struct IrRes { const char* data; int size; };
    const IrRes irs[3] = {
        { BinaryData::abandoned_cathedral_ir_wav, BinaryData::abandoned_cathedral_ir_wavSize },
        { BinaryData::underground_crypt_ir_wav,   BinaryData::underground_crypt_ir_wavSize },
        { BinaryData::ancient_monastery_ir_wav,   BinaryData::ancient_monastery_ir_wavSize }
    };
    for (int i = 0; i < 3; ++i) {
        cathedralConvs[static_cast<size_t>(i)].reset();
        cathedralConvs[static_cast<size_t>(i)].prepare(spec);
        cathedralConvs[static_cast<size_t>(i)].loadImpulseResponse(
            irs[i].data, static_cast<size_t>(irs[i].size),
            juce::dsp::Convolution::Stereo::yes,
            juce::dsp::Convolution::Trim::yes,
            0,
            juce::dsp::Convolution::Normalise::yes
        );
    }
}

void AbyssalAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    synth.prepare(sampleRate);
    convScratch.setSize(2, std::max(64, samplesPerBlock), false, true, false);
    loadEmbeddedIRs(sampleRate, samplesPerBlock);
}

void AbyssalAudioProcessor::releaseResources() {
    synth.reset();
}

bool AbyssalAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void AbyssalAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    if (numChannels < 2 || numSamples <= 0) {
        buffer.clear();
        return;
    }

    buffer.clear();

    // Merge virtual UI keyboard MIDI events cleanly
    keyboardState.processNextMidiBuffer(midiMessages, 0, numSamples, true);

    AbyssalPatchState state = paramCache.readState();
    const auto playMode = state.playMode;

    float* outL = buffer.getWritePointer(0);
    float* outR = buffer.getWritePointer(1);

    int samplePos = 0;
    for (const auto metadata : midiMessages) {
        const int eventPos = std::clamp(metadata.samplePosition, 0, numSamples);
        if (eventPos > samplePos) {
            synth.processBlock(state, outL + samplePos, outR + samplePos, eventPos - samplePos);
            samplePos = eventPos;
        }

        const auto msg = metadata.getMessage();
        if (msg.isNoteOn()) {
            synth.noteOn(msg.getNoteNumber(), msg.getFloatVelocity(), playMode, &state.voice);
        } else if (msg.isNoteOff()) {
            synth.noteOff(msg.getNoteNumber(), playMode, state.voice.synthMode);
        } else if (msg.isSustainPedalOn()) {
            synth.setSustainPedal(true, state.voice.synthMode);
        } else if (msg.isSustainPedalOff()) {
            synth.setSustainPedal(false, state.voice.synthMode);
        } else if (msg.isPitchWheel()) {
            float pb = (static_cast<float>(msg.getPitchWheelValue()) - 8192.0f) / 8192.0f;
            synth.setPitchBend(pb, 2.0f);
        } else if (msg.isController() && msg.getControllerNumber() == 1) {
            synth.setModWheel(static_cast<float>(msg.getControllerValue()) / 127.0f);
        } else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
            synth.allNotesOff();
        }
    }

    if (samplePos < numSamples) {
        synth.processBlock(state, outL + samplePos, outR + samplePos, numSamples - samplePos);
    }

    // Optional real Cathedral IR Convolution send (zero allocation using pre-allocated convScratch)
    float convMix = clampf(state.cathedral.convMix * (0.4f + state.macros.masterCathedral * 0.6f), 0.0f, 0.85f);
    if (convMix > 0.01f && convScratch.getNumSamples() >= numSamples) {
        int irIdx = std::clamp(static_cast<int>(paramCache.cathIR ? paramCache.cathIR->load(std::memory_order_relaxed) : 0.0f), 0, 2);
        convScratch.copyFrom(0, 0, outL, numSamples);
        convScratch.copyFrom(1, 0, outR, numSamples);
        juce::dsp::AudioBlock<float> block(convScratch.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        cathedralConvs[static_cast<size_t>(irIdx)].process(ctx);

        const float* irL = convScratch.getReadPointer(0);
        const float* irR = convScratch.getReadPointer(1);
        float dryG = 1.0f - convMix * 0.35f;
        float wetG = convMix * 0.65f;
        for (int i = 0; i < numSamples; ++i) {
            outL[i] = clampf(outL[i] * dryG + irL[i] * wetG, -0.98f, 0.98f);
            outR[i] = clampf(outR[i] * dryG + irR[i] * wetG, -0.98f, 0.98f);
        }
    }

    float pkL = 0.0f, pkR = 0.0f;
    for (int i = 0; i < numSamples; ++i) {
        pkL = std::max(pkL, std::fabs(outL[i]));
        pkR = std::max(pkR, std::fabs(outR[i]));
    }
    outputPeakL.store(pkL, std::memory_order_relaxed);
    outputPeakR.store(pkR, std::memory_order_relaxed);
    activeVoiceCount.store(synth.getActiveVoiceCount(), std::memory_order_relaxed);
}

int AbyssalAudioProcessor::getNumPrograms() { return presetManager.getNumPresets(); }
int AbyssalAudioProcessor::getCurrentProgram() { return presetManager.getCurrentIndex(); }
void AbyssalAudioProcessor::setCurrentProgram(int index) { presetManager.loadPreset(index); }
const juce::String AbyssalAudioProcessor::getProgramName(int index) { return presetManager.getPreset(index).name; }
void AbyssalAudioProcessor::changeProgramName(int, const juce::String&) {}

void AbyssalAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    auto xml = state.createXml();
    if (xml) {
        xml->setAttribute("currentPresetIndex", presetManager.getCurrentIndex());
        xml->setAttribute("genDarkness", genParams.darkness);
        xml->setAttribute("genMelancholy", genParams.melancholy);
        xml->setAttribute("genAncient", genParams.ancient);
        xml->setAttribute("genDegradation", genParams.degradation);
        xml->setAttribute("genDissonance", genParams.dissonance);
        xml->setAttribute("genAtmosphere", genParams.atmosphere);
        xml->setAttribute("genDensity", genParams.density);
        xml->setAttribute("genInstability", genParams.instability);
        xml->setAttribute("genColdness", genParams.coldness);
        xml->setAttribute("genReverbDepth", genParams.reverbDepth);
        xml->setAttribute("genMode", static_cast<int>(genParams.mode));
        xml->setAttribute("genStrength", static_cast<int>(genParams.strength));
        copyXmlToBinary(*xml, destData);
    }
}

void AbyssalAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    if (data == nullptr || sizeInBytes <= 0) return;
    if (auto xml = getXmlFromBinary(data, sizeInBytes)) {
        if (xml->hasTagName(apvts.state.getType())) {
            genParams.darkness    = static_cast<float>(xml->getDoubleAttribute("genDarkness", 65.0));
            genParams.melancholy  = static_cast<float>(xml->getDoubleAttribute("genMelancholy", 60.0));
            genParams.ancient     = static_cast<float>(xml->getDoubleAttribute("genAncient", 55.0));
            genParams.degradation = static_cast<float>(xml->getDoubleAttribute("genDegradation", 40.0));
            genParams.dissonance  = static_cast<float>(xml->getDoubleAttribute("genDissonance", 25.0));
            genParams.atmosphere  = static_cast<float>(xml->getDoubleAttribute("genAtmosphere", 70.0));
            genParams.density     = static_cast<float>(xml->getDoubleAttribute("genDensity", 55.0));
            genParams.instability = static_cast<float>(xml->getDoubleAttribute("genInstability", 35.0));
            genParams.coldness    = static_cast<float>(xml->getDoubleAttribute("genColdness", 45.0));
            genParams.reverbDepth = static_cast<float>(xml->getDoubleAttribute("genReverbDepth", 70.0));
            genParams.mode        = static_cast<ForgottenGenMode>(xml->getIntAttribute("genMode", 0));
            genParams.strength    = static_cast<GenStrength>(xml->getIntAttribute("genStrength", 1));
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
        }
    }
}

void AbyssalAudioProcessor::runForgottenGenerator(GenSection section) {
    AbyssalPatchState cur = paramCache.readState();
    AbyssalPatchState next = forgottenGen.generate(cur, genParams, paramLocks, section);
    int irIdx = std::clamp(static_cast<int>(paramCache.cathIR ? paramCache.cathIR->load() : 0.0f), 0, 2);
    applyPatchStateToAPVTS(apvts, next, irIdx);
}

void AbyssalAudioProcessor::undoForgottenGenerator() {
    if (!forgottenGen.canUndo()) return;
    AbyssalPatchState cur = paramCache.readState();
    AbyssalPatchState prev = forgottenGen.undo(cur);
    int irIdx = std::clamp(static_cast<int>(paramCache.cathIR ? paramCache.cathIR->load() : 0.0f), 0, 2);
    applyPatchStateToAPVTS(apvts, prev, irIdx);
}

juce::AudioProcessorEditor* AbyssalAudioProcessor::createEditor() {
    return new AbyssalAudioProcessorEditor(*this);
}

} // namespace abyssal

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new abyssal::AbyssalAudioProcessor();
}
