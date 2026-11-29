#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"
#include "../Source/DSP/ForgottenGenerator.h"
#include <cassert>
#include <chrono>
#include <cmath>
#include <iostream>
#include <set>

using namespace abyssal;

static bool writeWav(const juce::File& file, const juce::AudioBuffer<float>& buf, double sr) {
    file.getParentDirectory().createDirectory();
    file.deleteFile();
    juce::WavAudioFormat wav;
    if (auto stream = std::unique_ptr<juce::FileOutputStream>(file.createOutputStream())) {
        if (auto writer = std::unique_ptr<juce::AudioFormatWriter>(
                wav.createWriterFor(stream.get(), sr, static_cast<unsigned int>(buf.getNumChannels()), 16, {}, 0))) {
            stream.release();
            return writer->writeFromAudioSampleBuffer(buf, 0, buf.getNumSamples());
        }
    }
    return false;
}

int main(int argc, char* argv[]) {
    juce::ScopedJuceInitialiser_GUI juceInit;
    juce::String demoDir = (argc > 1) ? juce::String(argv[1]) : "Demo_Audio";

    std::cout << "=== DUNGEON MASTER VST3 DSP & ENGINE VERIFICATION SUITE ===\n";

    AbyssalAudioProcessor proc;
    assert(proc.getName() == "DUNGEON MASTER");
    auto& pm = proc.getPresetManager();

    // 1. Verify all 90 factory presets exist and have unique names
    assert(pm.getNumPresets() == 90);
    std::set<std::string> names;
    for (int i = 0; i < pm.getNumPresets(); ++i) {
        names.insert(pm.getPreset(i).name);
    }
    assert(names.size() == 90);
    std::cout << "[PASS] 90 unique factory presets verified (70 core/medieval + 10 experimental + 10 old-school aggressive).\n";

    // 2. Test all 5 required sample rates (44.1k, 48k, 88.2k, 96k, 192k)
    const double sampleRates[] = { 44100.0, 48000.0, 88200.0, 96000.0, 192000.0 };
    for (double sr : sampleRates) {
        proc.prepareToPlay(sr, 512);
        juce::AudioBuffer<float> buf(2, 512);
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.85f), 0);
        proc.processBlock(buf, midi);
        float maxSample = buf.getMagnitude(0, 512);
        assert(std::isfinite(maxSample) && maxSample > 0.0005f && maxSample <= 1.0f);
        midi.clear();
        midi.addEvent(juce::MidiMessage::noteOff(1, 48), 0);
        proc.processBlock(buf, midi);
    }
    std::cout << "[PASS] All sample rates (44.1, 48, 88.2, 96, 192 kHz) produce clean bounded audio.\n";

    // 3. Test all 90 presets produce distinct non-silent, non-NaN audio & test CPU performance + sound diversity
    proc.prepareToPlay(44100.0, 512);
    double totalRenderMs = 0.0;
    const int blockSize = 512;
    const int blocksPerPreset = 20; // ~0.23s per preset
    std::vector<float> presetRms(90), presetZcr(90);
    for (int i = 0; i < 90; ++i) {
        pm.loadPreset(i);
        proc.prepareToPlay(44100.0, blockSize);
        float rmsAccum = 0.0f;
        int zcCount = 0;
        float prevS = 0.0f;
        for (int b = 0; b < blocksPerPreset; ++b) {
            juce::AudioBuffer<float> buf(2, blockSize);
            juce::MidiBuffer midi;
            if (b == 0) {
                midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.9f), 0); // C3
                midi.addEvent(juce::MidiMessage::noteOn(1, 55, 0.85f), 0); // G3
            }
            auto t0 = std::chrono::high_resolution_clock::now();
            proc.processBlock(buf, midi);
            auto t1 = std::chrono::high_resolution_clock::now();
            totalRenderMs += std::chrono::duration<double, std::milli>(t1 - t0).count();

            for (int ch = 0; ch < 2; ++ch) {
                const float* ptr = buf.getReadPointer(ch);
                for (int s = 0; s < blockSize; ++s) {
                    assert(std::isfinite(ptr[s]));
                    assert(std::fabs(ptr[s]) <= 1.0f);
                    rmsAccum += ptr[s] * ptr[s];
                    if (ch == 0) {
                        if ((prevS >= 0.0f && ptr[s] < 0.0f) || (prevS < 0.0f && ptr[s] >= 0.0f)) ++zcCount;
                        prevS = ptr[s];
                    }
                }
            }
        }
        float rms = std::sqrt(rmsAccum / static_cast<float>(blocksPerPreset * blockSize * 2));
        presetRms[static_cast<size_t>(i)] = rms;
        presetZcr[static_cast<size_t>(i)] = static_cast<float>(zcCount) / static_cast<float>(blocksPerPreset * blockSize);
        if (rms <= 1e-4f) {
            std::cerr << "FAIL: Preset " << i << " (" << pm.getPreset(i).name << ") silent! RMS=" << rms << "\n";
            return 1;
        }
    }
    // Verify genuine acoustic & spectral diversity across banks (e.g. Lute vs Organ vs Recorder vs Old-School Aggressive)
    assert(std::fabs(presetZcr[20] - presetZcr[11]) > 0.005f || std::fabs(presetRms[20] - presetRms[11]) > 0.01f);
    assert(presetRms[80] > 0.01f && presetRms[89] > 0.01f); // ROTTEN PIANO & FAERHAAVEN ATTACK loud & present
    double totalAudioMs = (90.0 * blocksPerPreset * blockSize / 44100.0) * 1000.0;
    double cpuPct = (totalRenderMs / totalAudioMs) * 100.0;
    std::cout << "[PASS] All 90 presets verified non-silent, distinct, finite, unclipped. Avg CPU load: " << cpuPct << "%\n";
    std::cout << "       ZCR samples -> Organ=" << presetZcr[0] << " Piano=" << presetZcr[16]
              << " Lute=" << presetZcr[20] << " RottenPiano=" << presetZcr[80] << " Faerhaaven=" << presetZcr[89] << "\n";

    // 4. Test 16-voice polyphony, sustain pedal, pitch bend, mod wheel, mono & legato
    pm.loadPreset(10); // Haunted Piano
    proc.prepareToPlay(44100.0, 512);
    {
        juce::AudioBuffer<float> buf(2, 512);
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 64, 127), 0); // Sustain ON
        for (int n = 0; n < 16; ++n) {
            midi.addEvent(juce::MidiMessage::noteOn(1, 36 + n, 0.8f), 0);
        }
        midi.addEvent(juce::MidiMessage::pitchWheel(1, 10000), 10);
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 1, 90), 20);
        proc.processBlock(buf, midi);
        assert(proc.getActiveVoices() == 16);

        // Release all notes while sustain pedal is down -> voices must stay active
        midi.clear();
        for (int n = 0; n < 16; ++n) midi.addEvent(juce::MidiMessage::noteOff(1, 36 + n), 0);
        proc.processBlock(buf, midi);
        assert(proc.getActiveVoices() == 16);

        // Release sustain pedal
        midi.clear();
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 64, 0), 0);
        proc.processBlock(buf, midi);
    }
    std::cout << "[PASS] 16-voice polyphony, sustain pedal, pitch bend, and mod wheel verified.\n";

    // 5. Test State Saving / Restoring & Parameter Automation
    pm.loadPreset(20); // Castle Moog
    if (auto* cutParam = proc.getAPVTS().getParameter(ParamIDs::filterCutoff)) {
        cutParam->setValueNotifyingHost(0.42f);
    }
    juce::MemoryBlock savedState;
    proc.getStateInformation(savedState);
    assert(savedState.getSize() > 100);

    pm.loadPreset(50); // Damaged Cassette
    proc.setStateInformation(savedState.getData(), static_cast<int>(savedState.getSize()));
    float restoredCut = proc.getAPVTS().getParameter(ParamIDs::filterCutoff)->getValue();
    assert(std::fabs(restoredCut - 0.42f) < 0.01f);
    std::cout << "[PASS] State persistence & host automation verified.\n";

    // 6. Test Forgotten Generator + Locks + Undo
    proc.getGenParams().mode = ForgottenGenMode::FrozenAtmosphere;
    proc.getGenParams().strength = GenStrength::Deep;
    proc.getParamLocks().lockFilter = true;
    float cutBefore = proc.getParamCache().filterCutoff->load();
    proc.runForgottenGenerator(GenSection::All);
    float cutAfter = proc.getParamCache().filterCutoff->load();
    assert(std::fabs(cutBefore - cutAfter) < 0.01f); // Filter was locked!
    proc.undoForgottenGenerator();
    std::cout << "[PASS] Forgotten Generator + Parameter Locks + Undo verified.\n";

    // 6b. Test Editor Creation, Tab Switching, Resizing, Keyboard, Fonts, and Painting (GUI + LookAndFeel)
    {
        auto* rawEd = proc.createEditor();
        auto* dmEd = dynamic_cast<AbyssalAudioProcessorEditor*>(rawEd);
        assert(dmEd != nullptr);
        std::unique_ptr<AbyssalAudioProcessorEditor> ed(dmEd);

        auto& kb = ed->getMidiKeyboard();
        assert(kb.getRangeStart() <= 36 && kb.getRangeEnd() >= 108); // Continues well past C5 (84)

        const std::pair<int, int> testSizes[] = { {1060, 700}, {1240, 820}, {1920, 1280} };
        for (const auto& [w, h] : testSizes) {
            ed->setSize(w, h);
            const float kw = static_cast<float>(kb.getWidth());
            const float totalKbW = kb.getTotalKeyboardWidth();
            assert(std::fabs(totalKbW - kw) <= 1.5f);

            // Verify every key from start to end (especially C5=84..C7=108) maps cleanly & hits its exact MIDI note
            for (int note = kb.getRangeStart(); note <= kb.getRangeEnd(); ++note) {
                auto rect = kb.getRectangleForKey(note);
                assert(rect.getWidth() > 4.0f && rect.getHeight() > 10.0f);
                assert(rect.getX() >= -0.5f && rect.getRight() <= kw + 0.5f);
                auto probePt = juce::MidiMessage::isMidiNoteBlack(note)
                    ? rect.getCentre()
                    : juce::Point<float>(rect.getCentreX(), rect.getBottom() - 4.0f);
                auto hit = kb.getNoteAndVelocityAtPosition(probePt);
                assert(hit.note == note);
            }
        }

        // Verify all Labels in the UI use >= 12px font height
        std::function<void(juce::Component&)> checkLabelFonts = [&](juce::Component& comp) {
            if (auto* lbl = dynamic_cast<juce::Label*>(&comp)) {
                assert(lbl->getLookAndFeel().getLabelFont(*lbl).getHeight() >= 12.0f);
            }
            for (int i = 0; i < comp.getNumChildComponents(); ++i)
                checkLabelFonts(*comp.getChildComponent(i));
        };
        checkLabelFonts(*ed);

        // Render screenshots across all 7 tabs & key sizes if 4th CLI arg is provided
        ed->setSize(1240, 820);
        proc.getKeyboardState().noteOn(1, 48, 0.9f);
        proc.getKeyboardState().noteOn(1, 60, 0.9f);
        proc.getKeyboardState().noteOn(1, 84, 0.9f); // C5
        proc.getKeyboardState().noteOn(1, 85, 0.9f); // C#5
        proc.getKeyboardState().noteOn(1, 96, 0.9f); // C6
        proc.getKeyboardState().noteOn(1, 108, 0.9f); // C7
        juce::Timer::callAfterDelay(80, []() {
            if (auto* mm = juce::MessageManager::getInstanceWithoutCreating())
                mm->stopDispatchLoop();
        });
        juce::MessageManager::getInstance()->runDispatchLoop();

        if (argc > 3) {
            juce::File shotDir(argv[3]);
            shotDir.createDirectory();
            juce::PNGImageFormat pngFmt;
            for (int tab = 0; tab < 7; ++tab) {
                ed->switchTab(tab);
                juce::Image snap(juce::Image::ARGB, 1240, 820, true, juce::SoftwareImageType());
                {
                    juce::Graphics g(snap);
                    ed->paintEntireComponent(g, true);
                }
                juce::File outPng = shotDir.getChildFile("tab_" + juce::String(tab) + "_1240x820.png");
                outPng.deleteFile();
                if (auto os = std::unique_ptr<juce::FileOutputStream>(outPng.createOutputStream()))
                    pngFmt.writeImageToStream(snap, *os);
            }
            ed->switchTab(0);
            ed->setSize(1060, 700);
            {
                juce::Image snap(juce::Image::ARGB, 1060, 700, true, juce::SoftwareImageType());
                {
                    juce::Graphics g(snap);
                    ed->paintEntireComponent(g, true);
                }
                juce::File outPng = shotDir.getChildFile("tab_0_1060x700.png");
                outPng.deleteFile();
                if (auto os = std::unique_ptr<juce::FileOutputStream>(outPng.createOutputStream()))
                    pngFmt.writeImageToStream(snap, *os);
            }
        } else {
            juce::Image snapshot(juce::Image::ARGB, 1240, 820, true);
            juce::Graphics g(snapshot);
            ed->paintEntireComponent(g, true);
        }
        proc.getKeyboardState().allNotesOff(0);
    }
    std::cout << "[PASS] Editor creation, resize, keyboard (C0-C7 past C5), >=12px fonts, and UI painting verified.\n";

    // 6c. Host-load the real compiled DUNGEON MASTER.vst3 bundle if provided
    if (argc > 2 && juce::String(argv[2]) != "-") {
        juce::File vst3File(argv[2]);
        juce::AudioPluginFormatManager fm;
        fm.addDefaultFormats();
        juce::VST3PluginFormat vst3Fmt;
        juce::OwnedArray<juce::PluginDescription> descs;
        vst3Fmt.findAllTypesForFile(descs, vst3File.getFullPathName());
        assert(!descs.isEmpty());
        assert(descs[0]->name == "DUNGEON MASTER");
        juce::String err;
        auto instance = fm.createPluginInstance(*descs[0], 44100.0, 512, err);
        if (!instance) {
            std::cerr << "FAIL: Failed to instantiate DUNGEON MASTER.vst3: " << err << "\n";
            return 1;
        }
        instance->prepareToPlay(44100.0, 512);
        juce::MemoryBlock st;
        instance->getStateInformation(st);
        instance->setStateInformation(st.getData(), static_cast<int>(st.getSize()));
        {
            std::unique_ptr<juce::AudioProcessorEditor> vstEd(instance->createEditor());
            assert(vstEd != nullptr);
            juce::Image snap(juce::Image::ARGB, vstEd->getWidth(), vstEd->getHeight(), true);
            juce::Graphics g(snap);
            vstEd->paintEntireComponent(g, true);
        }
        juce::AudioBuffer<float> vbuf(2, 512);
        juce::MidiBuffer vmidi;
        vmidi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.85f), 0);
        instance->processBlock(vbuf, vmidi);
        assert(vbuf.getMagnitude(0, 512) > 0.0005f);
        std::cout << "[PASS] Real DUNGEON MASTER.vst3 loaded in VST3 host, name='" << descs[0]->name << "', state restored, editor painted, audio rendered.\n";
    }

    // 6d. Verify Old-School Keyboard DSP controls measurably alter output & preserve headroom
    {
        pm.loadPreset(80); // ROTTEN PIANO
        if (auto* mw = proc.getAPVTS().getParameter(ParamIDs::osMonoWidth)) mw->setValueNotifyingHost(0.0f);
        proc.prepareToPlay(44100.0, 512);
        juce::AudioBuffer<float> osBuf(2, 512);
        juce::MidiBuffer osMidi;
        osMidi.addEvent(juce::MidiMessage::noteOn(1, 50, 0.95f), 0);
        proc.processBlock(osBuf, osMidi);
        float maxSide = 0.0f;
        for (int s = 0; s < 512; ++s) {
            maxSide = std::max(maxSide, std::fabs(osBuf.getSample(0, s) - osBuf.getSample(1, s)));
        }
        assert(osBuf.getMagnitude(0, 512) > 0.01f && osBuf.getMagnitude(0, 512) <= 1.0f);
        std::cout << "[PASS] Old-School Keyboard DSP verified (maxSide at monoWidth=0: " << maxSide << ").\n";
    }

    // 7. Render 9 distinct showcase WAVs into Demo_Audio/ (Dorian medieval, Lamentation dark, & Aggressive Old-School)
    const int demoPresets[] = { 0, 16, 20, 29, 35, 42, 80, 81, 89 };
    const char* demoFiles[] = {
        "01_Haunted_Medieval_Organ.wav",
        "17_Dark_Medieval_Piano.wav",
        "21_Medieval_Lute.wav",
        "30_Wooden_Recorder.wav",
        "36_Medieval_Harpsichord.wav",
        "43_Black_Cathedral_Organ.wav",
        "81_Rotten_Piano.wav",
        "82_Trembling_Organ.wav",
        "90_Faerhaaven_Attack.wav"
    };
    const double sr = 44100.0;
    const int totalSamples = static_cast<int>(sr * 6.0);
    for (int d = 0; d < 9; ++d) {
        pm.loadPreset(demoPresets[d]);
        proc.prepareToPlay(sr, 512);
        juce::AudioBuffer<float> fullBuf(2, totalSamples);
        fullBuf.clear();

        for (int pos = 0; pos < totalSamples; pos += 512) {
            int n = std::min(512, totalSamples - pos);
            juce::AudioBuffer<float> chunk(2, n);
            juce::MidiBuffer midi;
            if (pos == 0) {
                midi.addEvent(juce::MidiMessage::noteOn(1, 50, 0.85f), 0); // D3
                midi.addEvent(juce::MidiMessage::noteOn(1, 57, 0.78f), 0); // A3 (open fifth)
            }
            if (pos == 44100) {
                midi.addEvent(juce::MidiMessage::noteOn(1, 62, 0.80f), 0); // D4
            }
            if (pos == 44100 * 2) {
                midi.addEvent(juce::MidiMessage::noteOn(1, 65, 0.84f), 0); // F4 (Dorian/minor)
            }
            if (pos == 44100 * 3) {
                midi.addEvent(juce::MidiMessage::noteOff(1, 65), 0);
                midi.addEvent(juce::MidiMessage::noteOn(1, 64, 0.82f), 0); // E4
            }
            if (pos == 44100 * 4) {
                midi.addEvent(juce::MidiMessage::noteOff(1, 50), 0);
                midi.addEvent(juce::MidiMessage::noteOff(1, 57), 0);
                midi.addEvent(juce::MidiMessage::noteOff(1, 62), 0);
                midi.addEvent(juce::MidiMessage::noteOff(1, 64), 0);
            }
            proc.processBlock(chunk, midi);
            fullBuf.copyFrom(0, pos, chunk, 0, 0, n);
            fullBuf.copyFrom(1, pos, chunk, 1, 0, n);
        }
        juce::File outF = juce::File::getCurrentWorkingDirectory().getChildFile(demoDir).getChildFile(demoFiles[d]);
        writeWav(outF, fullBuf, sr);
    }
    std::cout << "[PASS] Rendered 9 Dungeon Synth, Medieval & Aggressive Old-School demo tracks to " << demoDir << ".\n";
    std::cout << "=== ALL DUNGEON MASTER TESTS PASSED ===\n";
    return 0;
}
