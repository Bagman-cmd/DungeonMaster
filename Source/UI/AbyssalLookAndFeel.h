#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace abyssal {

namespace Theme {
    inline const juce::Colour abyssBlack   { 0xFF08080A };
    inline const juce::Colour obsidian     { 0xFF111015 };
    inline const juce::Colour stoneDark    { 0xFF1A181F };
    inline const juce::Colour stoneMid     { 0xFF28252E };
    inline const juce::Colour ironBorder   { 0xFF423C48 };
    inline const juce::Colour bloodRed     { 0xFF8A2222 };
    inline const juce::Colour bloodBright  { 0xFFB03030 };
    inline const juce::Colour antiqueGold  { 0xFFC29E56 };
    inline const juce::Colour tarnishedGold{ 0xFF856B38 };
    inline const juce::Colour ivory        { 0xFFDAD2C2 };
    inline const juce::Colour mutedIvory   { 0xFFB2A99A };
    inline const juce::Colour frostSlate   { 0xFF6B8494 };
}

class AbyssalLookAndFeel : public juce::LookAndFeel_V4 {
public:
    AbyssalLookAndFeel() {
        setColour(juce::ResizableWindow::backgroundColourId, Theme::abyssBlack);
        setColour(juce::Label::textColourId, Theme::ivory);
        setColour(juce::ComboBox::backgroundColourId, Theme::stoneDark.withAlpha(0.86f));
        setColour(juce::ComboBox::textColourId, Theme::ivory);
        setColour(juce::ComboBox::outlineColourId, Theme::ironBorder);
        setColour(juce::ComboBox::arrowColourId, Theme::antiqueGold);
        setColour(juce::PopupMenu::backgroundColourId, Theme::obsidian);
        setColour(juce::PopupMenu::textColourId, Theme::ivory);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, Theme::bloodRed);
        setColour(juce::PopupMenu::highlightedTextColourId, Theme::ivory);
        setColour(juce::TextButton::buttonColourId, Theme::stoneDark.withAlpha(0.84f));
        setColour(juce::TextButton::buttonOnColourId, Theme::bloodRed.withAlpha(0.92f));
        setColour(juce::TextButton::textColourOffId, Theme::ivory);
        setColour(juce::TextButton::textColourOnId, Theme::antiqueGold);
        setColour(juce::TextEditor::backgroundColourId, Theme::abyssBlack.withAlpha(0.82f));
        setColour(juce::TextEditor::textColourId, Theme::ivory);
        setColour(juce::TextEditor::outlineColourId, Theme::ironBorder);
        setColour(juce::ToggleButton::textColourId, Theme::ivory);
        setColour(juce::ToggleButton::tickColourId, Theme::antiqueGold);
        setColour(juce::ListBox::backgroundColourId, Theme::obsidian.withAlpha(0.52f));
        setColour(juce::ListBox::textColourId, Theme::ivory);
        setColour(juce::ScrollBar::thumbColourId, Theme::tarnishedGold);
    }

    static void drawGothicPanel(juce::Graphics& g, juce::Rectangle<int> bounds, const juce::String& title,
                                juce::Colour accent = Theme::antiqueGold, float bgAlpha = 0.54f) {
        auto r = bounds.toFloat().reduced(1.0f);
        g.setColour(Theme::obsidian.withAlpha(bgAlpha));
        g.fillRoundedRectangle(r, 4.0f);

        g.setColour(Theme::ironBorder.withAlpha(0.90f));
        g.drawRoundedRectangle(r, 4.0f, 1.0f);

        // Corner medieval rivets / notches
        g.setColour(accent.withAlpha(0.75f));
        const float cs = 5.0f;
        g.drawLine(r.getX(), r.getY() + cs, r.getX(), r.getY(), 1.5f);
        g.drawLine(r.getX(), r.getY(), r.getX() + cs, r.getY(), 1.5f);
        g.drawLine(r.getRight() - cs, r.getY(), r.getRight(), r.getY(), 1.5f);
        g.drawLine(r.getRight(), r.getY(), r.getRight(), r.getY() + cs, 1.5f);
        g.drawLine(r.getX(), r.getBottom() - cs, r.getX(), r.getBottom(), 1.5f);
        g.drawLine(r.getX(), r.getBottom(), r.getX() + cs, r.getBottom(), 1.5f);
        g.drawLine(r.getRight() - cs, r.getBottom(), r.getRight(), r.getBottom(), 1.5f);
        g.drawLine(r.getRight(), r.getBottom() - cs, r.getRight(), r.getBottom(), 1.5f);

        if (title.isNotEmpty()) {
            auto header = bounds.removeFromTop(22);
            g.setColour(Theme::stoneDark.withAlpha(0.66f));
            g.fillRect(header.reduced(2, 2));
            g.setColour(accent);
            g.setFont(juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::bold)));
            g.drawText(title.toUpperCase(), header.reduced(8, 0), juce::Justification::centredLeft, true);
            g.setColour(accent.withAlpha(0.40f));
            g.drawLine(static_cast<float>(header.getX() + 4), static_cast<float>(header.getBottom()),
                       static_cast<float>(header.getRight() - 4), static_cast<float>(header.getBottom()), 1.0f);
        }
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override {
        auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                             static_cast<float>(width), static_cast<float>(height)).reduced(4.0f);
        float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.5f;
        float cx = bounds.getCentreX();
        float cy = bounds.getCentreY();
        float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Outer track
        juce::Path track;
        track.addCentredArc(cx, cy, radius - 1.5f, radius - 1.5f, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(Theme::stoneMid);
        g.strokePath(track, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Active antique gold / blood red arc
        juce::Colour arcCol = slider.findColour(juce::Slider::rotarySliderFillColourId);
        if (arcCol.isTransparent()) arcCol = Theme::antiqueGold;
        juce::Path valArc;
        valArc.addCentredArc(cx, cy, radius - 1.5f, radius - 1.5f, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(arcCol);
        g.strokePath(valArc, juce::PathStrokeType(2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Carved stone dial body
        float knobR = radius - 5.5f;
        if (knobR > 4.0f) {
            juce::ColourGradient grad(Theme::stoneMid, cx - knobR * 0.5f, cy - knobR * 0.5f,
                                      Theme::abyssBlack, cx + knobR * 0.7f, cy + knobR * 0.7f, true);
            g.setGradientFill(grad);
            g.fillEllipse(cx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f);

            g.setColour(Theme::ironBorder);
            g.drawEllipse(cx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f, 1.0f);

            // Pointer line
            float px1 = cx + std::sin(angle) * (knobR * 0.25f);
            float py1 = cy - std::cos(angle) * (knobR * 0.25f);
            float px2 = cx + std::sin(angle) * (knobR * 0.88f);
            float py2 = cy - std::cos(angle) * (knobR * 0.88f);
            g.setColour(Theme::ivory);
            g.drawLine(px1, py1, px2, py2, 2.0f);
        }
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float, float,
                          const juce::Slider::SliderStyle style, juce::Slider& slider) override {
        bool isVert = (style == juce::Slider::LinearVertical);
        g.setColour(Theme::abyssBlack);
        if (isVert) {
            float tx = x + width * 0.5f - 2.5f;
            g.fillRoundedRectangle(tx, static_cast<float>(y + 4), 5.0f, static_cast<float>(height - 8), 2.0f);
            g.setColour(Theme::antiqueGold);
            float fillH = static_cast<float>(y + height - 4) - sliderPos;
            g.fillRoundedRectangle(tx, sliderPos, 5.0f, std::max(0.0f, fillH), 2.0f);
            g.setColour(Theme::ivory);
            g.fillRoundedRectangle(x + width * 0.5f - 7.0f, sliderPos - 3.5f, 14.0f, 7.0f, 2.0f);
        } else {
            float ty = y + height * 0.5f - 2.5f;
            g.fillRoundedRectangle(static_cast<float>(x + 4), ty, static_cast<float>(width - 8), 5.0f, 2.0f);
            juce::Colour col = slider.findColour(juce::Slider::trackColourId);
            if (col.isTransparent()) col = Theme::bloodRed;
            g.setColour(col);
            g.fillRoundedRectangle(static_cast<float>(x + 4), ty, std::max(0.0f, sliderPos - (x + 4)), 5.0f, 2.0f);
            g.setColour(Theme::antiqueGold);
            g.fillRoundedRectangle(sliderPos - 4.0f, y + height * 0.5f - 7.0f, 8.0f, 14.0f, 2.0f);
        }
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& b, const juce::Colour& bg,
                              bool isHighlighted, bool isDown) override {
        auto r = b.getLocalBounds().toFloat().reduced(1.0f);
        juce::Colour c = b.getToggleState() ? Theme::bloodRed : bg;
        if (isDown) c = c.brighter(0.18f);
        else if (isHighlighted) c = c.brighter(0.10f);
        g.setColour(c);
        g.fillRoundedRectangle(r, 3.0f);
        g.setColour(b.getToggleState() ? Theme::antiqueGold : Theme::ironBorder);
        g.drawRoundedRectangle(r, 3.0f, 1.0f);
    }

    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override {
        return juce::Font(juce::FontOptions("Georgia", std::max(12.0f, std::min(12.5f, buttonHeight * 0.52f)), juce::Font::bold));
    }

    juce::Font getComboBoxFont(juce::ComboBox&) override {
        return juce::Font(juce::FontOptions("Georgia", 12.0f, juce::Font::plain));
    }

    juce::Font getLabelFont(juce::Label& label) override {
        auto f = label.getFont();
        if (f.getHeight() < 12.0f)
            return f.withHeight(12.0f);
        return f;
    }

    juce::Font getPopupMenuFont() override {
        return juce::Font(juce::FontOptions("Georgia", 13.5f, juce::Font::plain));
    }
};

} // namespace abyssal
