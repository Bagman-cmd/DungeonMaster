#pragma once

#include "AbyssalLookAndFeel.h"
#include "../Parameters/AbyssalParameters.h"
#include "../Presets/PresetManager.h"
#include "../DSP/ForgottenGenerator.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <memory>
#include <vector>

namespace abyssal {

// Rotary knob + caption + live numeric readout bound to APVTS
class AbyssalKnob : public juce::Component {
public:
    AbyssalKnob(juce::AudioProcessorValueTreeState& apvts,
                const juce::String& paramId,
                const juce::String& labelText,
                juce::Colour accent = Theme::antiqueGold)
        : labelStr(labelText), accentCol(accent) {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 62, 15);
        slider.setColour(juce::Slider::rotarySliderFillColourId, accentCol);
        slider.setColour(juce::Slider::textBoxTextColourId, Theme::ivory);
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(slider);

        label.setText(labelStr, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setBorderSize(juce::BorderSize<int>(0, 2, 0, 2));
        label.setMinimumHorizontalScale(0.85f);
        label.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
        label.setColour(juce::Label::textColourId, Theme::mutedIvory);
        addAndMakeVisible(label);

        attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, slider);
    }

    void resized() override {
        auto b = getLocalBounds();
        label.setBounds(b.removeFromTop(14));
        slider.setBounds(b);
    }

private:
    juce::String labelStr;
    juce::Colour accentCol;
    juce::Slider slider;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
};

// Local (non-APVTS) slider for Forgotten Generator 0-100 parameters
class LocalSliderControl : public juce::Component {
public:
    LocalSliderControl(const juce::String& name, float initialVal, std::function<void(float)> onChange)
        : callback(std::move(onChange)) {
        label.setText(name, juce::dontSendNotification);
        label.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
        label.setColour(juce::Label::textColourId, Theme::ivory);
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initialVal, juce::dontSendNotification);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 20);
        slider.setColour(juce::Slider::trackColourId, Theme::bloodRed);
        slider.setColour(juce::Slider::textBoxTextColourId, Theme::antiqueGold);
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider.onValueChange = [this]() {
            if (callback) callback(static_cast<float>(slider.getValue()));
        };
        addAndMakeVisible(slider);
    }

    void setValue(float v) { slider.setValue(v, juce::dontSendNotification); }

    void resized() override {
        auto b = getLocalBounds();
        label.setBounds(b.removeFromLeft(126));
        slider.setBounds(b);
    }

private:
    juce::Label label;
    juce::Slider slider;
    std::function<void(float)> callback;
};

class LabeledCombo : public juce::Component {
public:
    LabeledCombo(juce::AudioProcessorValueTreeState& apvts,
                 const juce::String& paramId,
                 const juce::String& caption) {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
        label.setColour(juce::Label::textColourId, Theme::mutedIvory);
        addAndMakeVisible(label);

        if (auto* choice = dynamic_cast<juce::AudioParameterChoice*>(apvts.getParameter(paramId))) {
            combo.addItemList(choice->choices, 1);
        }
        addAndMakeVisible(combo);
        attachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, paramId, combo);
    }

    void resized() override {
        auto b = getLocalBounds();
        label.setBounds(b.removeFromTop(15));
        combo.setBounds(b.reduced(1, 1));
    }

private:
    juce::Label label;
    juce::ComboBox combo;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attachment;
};

class LabeledToggle : public juce::Component {
public:
    LabeledToggle(juce::AudioProcessorValueTreeState& apvts,
                  const juce::String& paramId,
                  const juce::String& caption) {
        btn.setButtonText(caption);
        btn.setClickingTogglesState(true);
        addAndMakeVisible(btn);
        attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn);
    }

    void resized() override { btn.setBounds(getLocalBounds().reduced(2)); }

private:
    juce::TextButton btn;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
};

class StereoMeter : public juce::Component {
public:
    void setValues(float l, float r, int voices) noexcept {
        levelL = levelL * 0.7f + l * 0.3f;
        levelR = levelR * 0.7f + r * 0.3f;
        activeVoices = voices;
        repaint();
    }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat();
        g.setColour(Theme::abyssBlack.withAlpha(0.80f));
        g.fillRoundedRectangle(b, 3.0f);
        g.setColour(Theme::ironBorder);
        g.drawRoundedRectangle(b, 3.0f, 1.0f);

        auto meterArea = b.reduced(4.0f);
        auto txtArea = meterArea.removeFromBottom(15.0f);
        auto barL = meterArea.removeFromTop(meterArea.getHeight() * 0.5f).reduced(0, 1);
        auto barR = meterArea.reduced(0, 1);

        auto drawBar = [&](juce::Rectangle<float> r, float v) {
            g.setColour(Theme::stoneDark);
            g.fillRect(r);
            float w = std::clamp(v, 0.0f, 1.0f) * r.getWidth();
            g.setColour(v > 0.9f ? Theme::bloodBright : Theme::antiqueGold);
            g.fillRect(r.withWidth(w));
        };
        drawBar(barL, levelL);
        drawBar(barR, levelR);

        g.setColour(Theme::mutedIvory);
        g.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::plain)));
        g.drawText("Voices: " + juce::String(activeVoices) + "/16", txtArea, juce::Justification::centred, false);
    }

private:
    float levelL = 0.0f, levelR = 0.0f;
    int activeVoices = 0;
};

// Preset Vault panel with category filter, search, favorites, descriptions, and sample loader
class PresetVaultPanel : public juce::Component, public juce::ListBoxModel {
public:
    PresetVaultPanel(PresetManager& pm, std::function<void()> onPresetChanged,
                     std::function<void(int, const juce::File&)> onLoadSample)
        : presetMgr(pm), onPresetLoaded(std::move(onPresetChanged)), onCustomSample(std::move(onLoadSample)) {
        addAndMakeVisible(categoryBox);
        categoryBox.addItemList(presetMgr.getCategories(), 1);
        categoryBox.setSelectedItemIndex(0, juce::dontSendNotification);
        categoryBox.onChange = [this]() { refreshFilter(); };

        addAndMakeVisible(searchBox);
        searchBox.setTextToShowWhenEmpty("Search 80+ dark presets...", Theme::mutedIvory);
        searchBox.onTextChange = [this]() { refreshFilter(); };

        addAndMakeVisible(favBtn);
        favBtn.setButtonText("Toggle Favorite");
        favBtn.onClick = [this]() {
            int row = listBox.getSelectedRow();
            if (row >= 0 && row < static_cast<int>(filteredIndices.size())) {
                presetMgr.toggleFavorite(filteredIndices[static_cast<size_t>(row)]);
                refreshFilter();
            }
        };

        addAndMakeVisible(loadSampleBtn);
        loadSampleBtn.setButtonText("Load Custom WAV Sample...");
        loadSampleBtn.onClick = [this]() { openSampleChooser(); };

        addAndMakeVisible(sampleSlotBox);
        sampleSlotBox.addItemList({
            "Slot 1: Medieval Bells", "Slot 2: Church Organ", "Slot 3: Harpsichord", "Slot 4: Ancient Piano",
            "Slot 5: Choir Textures", "Slot 6: Wind", "Slot 7: Thunder", "Slot 8: Rain",
            "Slot 9: Fire", "Slot 10: Stone Ambience", "Slot 11: Metallic Impacts", "Slot 12: Distant Drones",
            "Slot 13: Creaking Doors", "Slot 14: Dark Atmos", "Slot 15: Medieval Lute", "Slot 16: Ancient Harp",
            "Slot 17: Wooden Recorder", "Slot 18: Harmonium", "Slot 19: Dulcimer/Psaltery", "Slot 20: Hurdy-Gurdy"
        }, 1);
        sampleSlotBox.setSelectedItemIndex(0, juce::dontSendNotification);

        addAndMakeVisible(listBox);
        listBox.setModel(this);
        listBox.setRowHeight(26);
        listBox.setOpaque(false);

        addAndMakeVisible(descLabel);
        descLabel.setJustificationType(juce::Justification::topLeft);
        descLabel.setColour(juce::Label::textColourId, Theme::ivory);
        descLabel.setFont(juce::Font(juce::FontOptions("Georgia", 12.5f, juce::Font::italic)));

        refreshFilter();
    }

    ~PresetVaultPanel() override {
        listBox.setModel(nullptr);
    }

    void refreshFilter() {
        filteredIndices = presetMgr.getFilteredIndices(categoryBox.getText(), searchBox.getText());
        listBox.updateContent();
        listBox.repaint();
        updateDesc();
    }

    int getNumRows() override { return static_cast<int>(filteredIndices.size()); }

    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override {
        if (rowNumber < 0 || rowNumber >= static_cast<int>(filteredIndices.size())) return;
        int pIdx = filteredIndices[static_cast<size_t>(rowNumber)];
        const auto& p = presetMgr.getPreset(pIdx);
        bool isCur = (pIdx == presetMgr.getCurrentIndex());

        if (rowIsSelected || isCur) {
            g.setColour(isCur ? Theme::bloodRed.withAlpha(0.70f) : Theme::stoneMid);
            g.fillRect(0, 0, width, height);
        }
        g.setColour(p.isFavorite ? Theme::antiqueGold : Theme::ivory);
        g.setFont(juce::Font(juce::FontOptions("Georgia", 12.5f, isCur ? juce::Font::bold : juce::Font::plain)));
        juce::String star = p.isFavorite ? "* " : "  ";
        g.drawText(star + juce::String(pIdx + 1).paddedLeft('0', 2) + ". " + juce::String(p.name),
                   8, 0, width - 205, height, juce::Justification::centredLeft, true);

        g.setColour(Theme::mutedIvory);
        g.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::plain)));
        g.drawText(p.category, width - 195, 0, 185, height, juce::Justification::centredRight, true);
    }

    void listBoxItemClicked(int row, const juce::MouseEvent&) override {
        if (row < 0 || row >= static_cast<int>(filteredIndices.size())) return;
        presetMgr.loadPreset(filteredIndices[static_cast<size_t>(row)]);
        updateDesc();
        listBox.repaint();
        if (onPresetLoaded) onPresetLoaded();
    }

    void paint(juce::Graphics& g) override {
        AbyssalLookAndFeel::drawGothicPanel(g, getLocalBounds(), "PRESET VAULT & SAMPLE LOADER");
    }

    void resized() override {
        auto b = getLocalBounds().reduced(10);
        b.removeFromTop(22);
        auto top = b.removeFromTop(26);
        categoryBox.setBounds(top.removeFromLeft(180));
        top.removeFromLeft(8);
        searchBox.setBounds(top.removeFromLeft(280));
        top.removeFromLeft(8);
        favBtn.setBounds(top.removeFromLeft(130));
        b.removeFromTop(6);

        auto right = b.removeFromRight(330);
        b.removeFromRight(10);
        listBox.setBounds(b);

        descLabel.setBounds(right.removeFromTop(140));
        right.removeFromTop(10);
        sampleSlotBox.setBounds(right.removeFromTop(26));
        right.removeFromTop(6);
        loadSampleBtn.setBounds(right.removeFromTop(28));
    }

private:
    PresetManager& presetMgr;
    std::function<void()> onPresetLoaded;
    std::function<void(int, const juce::File&)> onCustomSample;
    std::vector<int> filteredIndices;
    std::unique_ptr<juce::FileChooser> fileChooser;

    juce::ComboBox categoryBox, sampleSlotBox;
    juce::TextEditor searchBox;
    juce::TextButton favBtn, loadSampleBtn;
    juce::ListBox listBox;
    juce::Label descLabel;

    void updateDesc() {
        const auto& p = presetMgr.getCurrentPreset();
        const auto authorText = juce::String(p.author).replace("ABYSSAL", "DUNGEON MASTER");
        descLabel.setText(juce::String(p.name) + "\n[" + p.category + " | " + authorText + "]\n\n" + p.description,
                          juce::dontSendNotification);
    }

    void openSampleChooser() {
        fileChooser = std::make_unique<juce::FileChooser>("Select 16-bit WAV Sample for DUNGEON MASTER", juce::File{}, "*.wav");
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                auto file = fc.getResult();
                if (file.existsAsFile() && onCustomSample) {
                    onCustomSample(sampleSlotBox.getSelectedItemIndex(), file);
                }
            });
    }
};

// Responsive gothic MIDI keyboard filling the full component width across octaves (C0-C7)
class AbyssalKeyboardComponent : public juce::MidiKeyboardComponent {
public:
    explicit AbyssalKeyboardComponent(juce::MidiKeyboardState& kbState)
        : juce::MidiKeyboardComponent(kbState, juce::MidiKeyboardComponent::horizontalKeyboard) {
        setAvailableRange(24, 108); // C0 to C7 (85 keys, 50 white keys; continues smoothly past C5)
        setBlackNoteLengthProportion(0.62f);
        setBlackNoteWidthProportion(0.66f);
        setScrollButtonsVisible(true);
        setColour(juce::MidiKeyboardComponent::whiteNoteColourId, Theme::ivory.darker(0.22f));
        setColour(juce::MidiKeyboardComponent::blackNoteColourId, Theme::abyssBlack);
        setColour(juce::MidiKeyboardComponent::keySeparatorLineColourId, Theme::stoneDark);
        setColour(juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, Theme::antiqueGold.withAlpha(0.32f));
        setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId, Theme::bloodRed.withAlpha(0.90f));
        setColour(juce::MidiKeyboardComponent::textLabelColourId, Theme::abyssBlack.withAlpha(0.88f));
        setColour(juce::KeyboardComponentBase::upDownButtonBackgroundColourId, Theme::stoneDark);
        setColour(juce::KeyboardComponentBase::upDownButtonArrowColourId, Theme::antiqueGold);
    }

    static int countWhiteKeysInRange(int startNote, int endNote) noexcept {
        int count = 0;
        for (int n = startNote; n <= endNote; ++n) {
            if (!juce::MidiMessage::isMidiNoteBlack(n))
                ++count;
        }
        return count;
    }

    void resized() override {
        const float w = static_cast<float>(getWidth());
        if (w > 0.0f && !adjustingKeyWidth) {
            adjustingKeyWidth = true;
            const int whiteCount = std::max(1, countWhiteKeysInRange(getRangeStart(), getRangeEnd()));
            const float targetWidth = std::max(18.0f, w / static_cast<float>(whiteCount));
            setKeyWidth(targetWidth);
            adjustingKeyWidth = false;
        }
        juce::MidiKeyboardComponent::resized();
    }

    void drawWhiteNote(int midiNoteNumber, juce::Graphics& g, juce::Rectangle<float> area,
                       bool isDown, bool isOver, juce::Colour lineColour, juce::Colour textColour) override {
        juce::Colour baseCol = findColour(whiteNoteColourId);
        if (isDown)
            baseCol = baseCol.overlaidWith(findColour(keyDownOverlayColourId));
        if (isOver)
            baseCol = baseCol.overlaidWith(findColour(mouseOverKeyOverlayColourId));

        g.setColour(baseCol);
        g.fillRect(area);

        const auto text = getWhiteNoteText(midiNoteNumber);
        if (text.isNotEmpty()) {
            g.setColour(textColour);
            g.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
            const float blackBottom = getBlackNoteLength();
            auto textRect = area.withTop(std::min(area.getBottom() - 14.0f, blackBottom))
                                .withTrimmedBottom(1.0f);
            g.drawText(text, textRect, juce::Justification::centred, false);
        }

        if (!lineColour.isTransparent()) {
            g.setColour(lineColour);
            g.fillRect(area.withWidth(1.0f));
            if (midiNoteNumber == getRangeEnd())
                g.fillRect(area.withX(area.getRight() - 1.0f).withWidth(1.0f));
        }
    }

    void drawBlackNote(int /*midiNoteNumber*/, juce::Graphics& g, juce::Rectangle<float> area,
                       bool isDown, bool isOver, juce::Colour noteFillColour) override {
        auto c = noteFillColour;
        if (isDown)
            c = c.overlaidWith(findColour(keyDownOverlayColourId));
        if (isOver)
            c = c.overlaidWith(findColour(mouseOverKeyOverlayColourId));

        g.setColour(c);
        g.fillRect(area);

        if (isDown) {
            g.setColour(Theme::antiqueGold.withAlpha(0.75f));
            g.drawRect(area, 1.0f);
        } else {
            g.setColour(Theme::stoneMid.withAlpha(0.65f));
            const float w = area.getWidth();
            const float h = area.getHeight();
            g.fillRect(area.reduced(w * 0.14f, 0.0f).removeFromTop(h * 0.86f));
        }
    }

private:
    bool adjustingKeyWidth = false;
};

} // namespace abyssal
