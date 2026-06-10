#pragma once

#include "PluginProcessor.h"
#include "VelvetLookAndFeel.h"

// Vertical gain-reduction meter, fed from the processor's atomic.
class GainReductionMeter : public juce::Component,
                           private juce::Timer
{
public:
    explicit GainReductionMeter (std::atomic<float>& sourceDb) : source (sourceDb)
    {
        startTimerHz (30);
    }

    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override
    {
        const float target = source.load();
        // Snap up quickly, fall back smoothly.
        displayedDb += (target - displayedDb) * (target > displayedDb ? 0.7f : 0.15f);
        repaint();
    }

    std::atomic<float>& source;
    float displayedDb = 0.0f;

    static constexpr float maxRangeDb = 24.0f;
};

class VelvetCompEditor : public juce::AudioProcessorEditor
{
public:
    explicit VelvetCompEditor (VelvetCompProcessor&);
    ~VelvetCompEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<SliderAttachment> attachment;
    };

    void setupKnob (Knob& knob, const juce::String& paramID, const juce::String& title);
    void layoutKnob (Knob& knob, juce::Rectangle<int> area);

    VelvetCompProcessor& processor;
    VelvetLookAndFeel lookAndFeel;

    Knob threshold, ratio, attack, release, knee, makeup, mix;
    GainReductionMeter meter { processor.gainReductionDb };
    juce::Label meterLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelvetCompEditor)
};
