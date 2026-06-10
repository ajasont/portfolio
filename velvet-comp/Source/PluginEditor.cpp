#include "PluginEditor.h"

using namespace velvet::palette;

//==============================================================================
void GainReductionMeter::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (2.0f);

    g.setColour (panel);
    g.fillRoundedRectangle (bounds, 5.0f);

    auto inner = bounds.reduced (5.0f);

    // Scale ticks every 6 dB.
    g.setFont (juce::FontOptions (9.0f));
    for (int db = 0; db <= (int) maxRangeDb; db += 6)
    {
        const float yPos = inner.getY() + inner.getHeight() * (float) db / maxRangeDb;
        g.setColour (track);
        g.drawHorizontalLine ((int) yPos, inner.getX(), inner.getRight());
        g.setColour (textDim);
        g.drawText (juce::String (db), (int) inner.getX(), (int) yPos + 1,
                    (int) inner.getWidth(), 10, juce::Justification::centredLeft);
    }

    // Reduction bar grows downward from the top, like an analogue GR meter.
    const float amount = juce::jlimit (0.0f, 1.0f, displayedDb / maxRangeDb);
    if (amount > 0.001f)
    {
        auto bar = inner.removeFromTop (inner.getHeight() * amount).reduced (6.0f, 0.0f);
        g.setGradientFill (juce::ColourGradient (accent, bar.getTopLeft(),
                                                 accentDim, bar.getBottomLeft(), false));
        g.fillRoundedRectangle (bar, 2.0f);
    }
}

//==============================================================================
VelvetCompEditor::VelvetCompEditor (VelvetCompProcessor& p)
    : AudioProcessorEditor (p), processor (p)
{
    setLookAndFeel (&lookAndFeel);

    setupKnob (threshold, "threshold", "THRESHOLD");
    setupKnob (ratio,     "ratio",     "RATIO");
    setupKnob (attack,    "attack",    "ATTACK");
    setupKnob (release,   "release",   "RELEASE");
    setupKnob (knee,      "knee",      "KNEE");
    setupKnob (makeup,    "makeup",    "MAKEUP");
    setupKnob (mix,       "mix",       "MIX");

    addAndMakeVisible (meter);
    meterLabel.setText ("GR", juce::dontSendNotification);
    meterLabel.setJustificationType (juce::Justification::centred);
    meterLabel.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    meterLabel.setColour (juce::Label::textColourId, textDim);
    addAndMakeVisible (meterLabel);

    setSize (700, 410);
}

VelvetCompEditor::~VelvetCompEditor()
{
    setLookAndFeel (nullptr);
}

void VelvetCompEditor::setupKnob (Knob& knob, const juce::String& paramID, const juce::String& title)
{
    knob.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 84, 18);
    addAndMakeVisible (knob.slider);

    knob.label.setText (title, juce::dontSendNotification);
    knob.label.setJustificationType (juce::Justification::centred);
    knob.label.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    knob.label.setColour (juce::Label::textColourId, textDim);
    addAndMakeVisible (knob.label);

    knob.attachment = std::make_unique<SliderAttachment> (processor.apvts, paramID, knob.slider);
}

void VelvetCompEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill (juce::ColourGradient (backgroundTop, bounds.getTopLeft(),
                                             backgroundBot, bounds.getBottomLeft(), false));
    g.fillAll();

    // Header
    auto header = getLocalBounds().removeFromTop (64).reduced (24, 0).toFloat();

    juce::AttributedString title;
    title.append ("VELVET ", juce::FontOptions (26.0f, juce::Font::bold), textBright);
    title.append ("COMP",    juce::FontOptions (26.0f), accent);
    title.setJustification (juce::Justification::centredLeft);
    title.draw (g, header);

    g.setColour (textDim);
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("smooth soft-knee compressor", header, juce::Justification::centredRight);

    g.setColour (track);
    g.drawHorizontalLine (64, 24.0f, (float) getWidth() - 24.0f);
}

void VelvetCompEditor::layoutKnob (Knob& knob, juce::Rectangle<int> area)
{
    knob.label.setBounds (area.removeFromTop (16));
    knob.slider.setBounds (area);
}

void VelvetCompEditor::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop (72);
    bounds.reduce (24, 12);

    // Meter column on the right.
    auto meterArea = bounds.removeFromRight (74);
    meterLabel.setBounds (meterArea.removeFromTop (16));
    meter.setBounds (meterArea.reduced (8, 4));
    bounds.removeFromRight (12);

    // Big threshold knob on the left.
    auto thresholdArea = bounds.removeFromLeft (220);
    layoutKnob (threshold, thresholdArea.reduced (8));

    // Two rows of three small knobs.
    auto topRow    = bounds.removeFromTop (bounds.getHeight() / 2);
    auto bottomRow = bounds;
    const int colW = topRow.getWidth() / 3;

    layoutKnob (ratio,   topRow.removeFromLeft (colW).reduced (6));
    layoutKnob (attack,  topRow.removeFromLeft (colW).reduced (6));
    layoutKnob (release, topRow.reduced (6));

    layoutKnob (knee,   bottomRow.removeFromLeft (colW).reduced (6));
    layoutKnob (makeup, bottomRow.removeFromLeft (colW).reduced (6));
    layoutKnob (mix,    bottomRow.reduced (6));
}
