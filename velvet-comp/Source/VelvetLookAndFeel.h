// Custom look-and-feel: charcoal panels, amber accent arcs, minimal chrome.

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace velvet::palette
{
const juce::Colour backgroundTop  { 0xff17181d };
const juce::Colour backgroundBot  { 0xff0e0f12 };
const juce::Colour panel          { 0xff1d1f26 };
const juce::Colour track          { 0xff2b2e37 };
const juce::Colour accent         { 0xffffb454 };
const juce::Colour accentDim      { 0xff8a6430 };
const juce::Colour textBright     { 0xffe8e6e1 };
const juce::Colour textDim        { 0xff8b8e98 };
const juce::Colour knobTop        { 0xff2a2d36 };
const juce::Colour knobBot        { 0xff171920 };
} // namespace velvet::palette

class VelvetLookAndFeel : public juce::LookAndFeel_V4
{
public:
    VelvetLookAndFeel()
    {
        setColour (juce::Slider::textBoxTextColourId, velvet::palette::textBright);
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        setColour (juce::Slider::textBoxHighlightColourId, velvet::palette::accentDim);
        setColour (juce::Label::textColourId, velvet::palette::textDim);
        setColour (juce::TextEditor::textColourId, velvet::palette::textBright);
        setColour (juce::TextEditor::highlightedTextColourId, velvet::palette::textBright);
        setColour (juce::CaretComponent::caretColourId, velvet::palette::accent);
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override
    {
        using namespace velvet::palette;

        auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (6.0f);
        const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        const auto centre  = bounds.getCentre();
        const float angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        const float lineW     = juce::jmax (2.5f, radius * 0.09f);
        const float arcRadius = radius - lineW * 0.5f;

        juce::Path trackArc;
        trackArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                rotaryStartAngle, rotaryEndAngle, true);
        g.setColour (track);
        g.strokePath (trackArc, juce::PathStrokeType (lineW, juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));

        juce::Path valueArc;
        valueArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                rotaryStartAngle, angle, true);
        g.setColour (accent);
        g.strokePath (valueArc, juce::PathStrokeType (lineW, juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));

        const float bodyRadius = arcRadius - lineW * 1.6f;
        const juce::Rectangle<float> body (centre.x - bodyRadius, centre.y - bodyRadius,
                                           bodyRadius * 2.0f, bodyRadius * 2.0f);
        g.setGradientFill (juce::ColourGradient (knobTop, body.getTopLeft(),
                                                 knobBot, body.getBottomLeft(), false));
        g.fillEllipse (body);
        g.setColour (juce::Colour (0xff0a0b0e));
        g.drawEllipse (body, 1.2f);

        const auto tip  = centre.getPointOnCircumference (bodyRadius * 0.82f, angle);
        const auto base = centre.getPointOnCircumference (bodyRadius * 0.40f, angle);
        g.setColour (textBright);
        g.drawLine ({ base, tip }, juce::jmax (2.0f, lineW * 0.7f));
    }

    juce::Label* createSliderTextBox (juce::Slider& slider) override
    {
        auto* label = LookAndFeel_V4::createSliderTextBox (slider);
        label->setFont (juce::FontOptions (13.0f));
        label->setColour (juce::Label::textColourId, velvet::palette::textBright);
        label->setJustificationType (juce::Justification::centred);
        return label;
    }
};
