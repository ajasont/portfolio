#pragma once

#include <JuceHeader.h>

// Dark, minimal theme: deep slate panels with a violet-to-blue accent
// gradient, rounded corners everywhere, and arc-style rotary knobs.
class ChordsmithLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static const juce::Colour background, panel, panelLight, accent, accentAlt, text, textDim;

    ChordsmithLookAndFeel()
    {
        setColour (juce::ResizableWindow::backgroundColourId, background);

        setColour (juce::Label::textColourId, text);

        setColour (juce::Slider::textBoxTextColourId, textDim);
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

        setColour (juce::TextButton::buttonColourId, panelLight);
        setColour (juce::TextButton::buttonOnColourId, accent);
        setColour (juce::TextButton::textColourOffId, textDim);
        setColour (juce::TextButton::textColourOnId, juce::Colours::white);

        setColour (juce::ToggleButton::textColourId, text);
        setColour (juce::ToggleButton::tickColourId, accent);

        setColour (juce::ComboBox::backgroundColourId, panelLight);
        setColour (juce::ComboBox::textColourId, text);
        setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
        setColour (juce::ComboBox::arrowColourId, textDim);

        setColour (juce::PopupMenu::backgroundColourId, panel);
        setColour (juce::PopupMenu::textColourId, text);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, accent.withAlpha (0.35f));
        setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider& slider) override
    {
        const auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (6.0f);
        const auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
        const auto centre = bounds.getCentre();
        const auto lineWidth = juce::jmax (3.0f, radius * 0.14f);
        const auto arcRadius = radius - lineWidth / 2.0f;
        const float alpha = slider.isEnabled() ? 1.0f : 0.35f;

        juce::Path track;
        track.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                             rotaryStartAngle, rotaryEndAngle, true);
        g.setColour (panelLight.withMultipliedAlpha (alpha));
        g.strokePath (track, juce::PathStrokeType (lineWidth, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));

        const auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        if (sliderPos > 0.001f)
        {
            juce::Path value;
            value.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                 rotaryStartAngle, angle, true);
            g.setGradientFill (juce::ColourGradient (accent.withAlpha (alpha),
                                                     bounds.getX(), bounds.getBottom(),
                                                     accentAlt.withAlpha (alpha),
                                                     bounds.getRight(), bounds.getY(), false));
            g.strokePath (value, juce::PathStrokeType (lineWidth, juce::PathStrokeType::curved,
                                                       juce::PathStrokeType::rounded));
        }

        const auto thumbRadius = arcRadius - lineWidth * 1.8f;
        const juce::Point<float> thumb (
            centre.x + thumbRadius * std::cos (angle - juce::MathConstants<float>::halfPi),
            centre.y + thumbRadius * std::sin (angle - juce::MathConstants<float>::halfPi));
        g.setColour (text.withMultipliedAlpha (alpha));
        g.fillEllipse (juce::Rectangle<float> (lineWidth, lineWidth).withCentre (thumb));
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted,
                               bool shouldDrawButtonAsDown) override
    {
        const auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
        const float corner = 7.0f;

        if (button.getToggleState())
        {
            g.setGradientFill (juce::ColourGradient (accent, bounds.getX(), bounds.getBottom(),
                                                     accentAlt, bounds.getRight(), bounds.getY(),
                                                     false));
        }
        else
        {
            auto fill = backgroundColour;
            if (shouldDrawButtonAsDown)
                fill = fill.brighter (0.15f);
            else if (shouldDrawButtonAsHighlighted)
                fill = fill.brighter (0.08f);
            g.setColour (fill);
        }
        g.fillRoundedRectangle (bounds, corner);

        if (! button.getToggleState())
        {
            g.setColour (juce::Colours::white.withAlpha (0.06f));
            g.drawRoundedRectangle (bounds, corner, 1.0f);
        }
    }

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool) override
    {
        const float alpha = button.isEnabled() ? 1.0f : 0.35f;
        auto bounds = button.getLocalBounds().toFloat();

        // Pill-style switch on the left, label on the right.
        const float switchH = juce::jmin (20.0f, bounds.getHeight() - 4.0f);
        const float switchW = switchH * 1.8f;
        auto pill = juce::Rectangle<float> (bounds.getX(),
                                            bounds.getCentreY() - switchH / 2.0f,
                                            switchW, switchH);

        const bool on = button.getToggleState();
        if (on)
            g.setGradientFill (juce::ColourGradient (accent.withAlpha (alpha),
                                                     pill.getX(), pill.getBottom(),
                                                     accentAlt.withAlpha (alpha),
                                                     pill.getRight(), pill.getY(), false));
        else
            g.setColour (panelLight.brighter (shouldDrawButtonAsHighlighted ? 0.1f : 0.0f)
                                   .withMultipliedAlpha (alpha));
        g.fillRoundedRectangle (pill, switchH / 2.0f);

        const float knobD = switchH - 6.0f;
        const float knobX = on ? pill.getRight() - knobD - 3.0f : pill.getX() + 3.0f;
        g.setColour (juce::Colours::white.withMultipliedAlpha (alpha));
        g.fillEllipse (knobX, pill.getCentreY() - knobD / 2.0f, knobD, knobD);

        g.setColour (text.withMultipliedAlpha (alpha));
        g.setFont (juce::Font (juce::FontOptions (14.0f)));
        g.drawText (button.getButtonText(),
                    bounds.withTrimmedLeft (switchW + 8.0f).toNearestInt(),
                    juce::Justification::centredLeft);
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox& box) override
    {
        auto bounds = juce::Rectangle<int> (0, 0, width, height).toFloat().reduced (0.5f);
        g.setColour (findColour (juce::ComboBox::backgroundColourId)
                         .withMultipliedAlpha (box.isEnabled() ? 1.0f : 0.35f));
        g.fillRoundedRectangle (bounds, 7.0f);
        g.setColour (juce::Colours::white.withAlpha (0.06f));
        g.drawRoundedRectangle (bounds, 7.0f, 1.0f);

        juce::Path arrow;
        const auto arrowZone = bounds.removeFromRight (24.0f);
        arrow.startNewSubPath (arrowZone.getCentreX() - 4.0f, arrowZone.getCentreY() - 2.0f);
        arrow.lineTo (arrowZone.getCentreX(), arrowZone.getCentreY() + 3.0f);
        arrow.lineTo (arrowZone.getCentreX() + 4.0f, arrowZone.getCentreY() - 2.0f);
        g.setColour (findColour (juce::ComboBox::arrowColourId)
                         .withMultipliedAlpha (box.isEnabled() ? 1.0f : 0.35f));
        g.strokePath (arrow, juce::PathStrokeType (1.6f));
    }

    juce::Font getTextButtonFont (juce::TextButton&, int) override
    {
        return juce::Font (juce::FontOptions (14.0f, juce::Font::bold));
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override
    {
        return juce::Font (juce::FontOptions (14.0f));
    }
};

inline const juce::Colour ChordsmithLookAndFeel::background { 0xff121420 };
inline const juce::Colour ChordsmithLookAndFeel::panel      { 0xff1a1d2c };
inline const juce::Colour ChordsmithLookAndFeel::panelLight { 0xff262b3f };
inline const juce::Colour ChordsmithLookAndFeel::accent     { 0xff7c5cff };
inline const juce::Colour ChordsmithLookAndFeel::accentAlt  { 0xff4da6ff };
inline const juce::Colour ChordsmithLookAndFeel::text       { 0xffe8eaf2 };
inline const juce::Colour ChordsmithLookAndFeel::textDim    { 0xff8a90a8 };
