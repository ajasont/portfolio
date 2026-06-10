#pragma once

#include <JuceHeader.h>

#include "LookAndFeel.h"
#include "PluginProcessor.h"

class ChordsmithAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit ChordsmithAudioProcessorEditor (ChordsmithAudioProcessor&);
    ~ChordsmithAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    juce::Slider& setupKnob (juce::Slider&, juce::Label&, const juce::String& name);

    juce::Rectangle<int> headerArea, chordPanelArea, controlPanelArea,
                         chordDisplayArea, keyboardArea;

    ChordsmithAudioProcessor& processor;
    ChordsmithLookAndFeel lookAndFeel;

    juce::Label titleLabel, subtitleLabel, chordDisplayLabel,
                chordSectionLabel, scaleSectionLabel, performSectionLabel;

    juce::OwnedArray<juce::TextButton> chordButtons;

    juce::ToggleButton smartToggle { "Scale Lock" },
                       seventhsToggle { "7ths" },
                       bassToggle { "Bass Note" };
    juce::ComboBox keyBox, scaleBox;

    juce::Slider inversionSlider, octaveSlider, strumSlider, humanizeSlider;
    juce::Label inversionLabel, octaveLabel, strumLabel, humanizeLabel;

    juce::MidiKeyboardComponent keyboard;

    using APVTS = juce::AudioProcessorValueTreeState;
    std::unique_ptr<APVTS::ButtonAttachment> smartAttachment, seventhsAttachment, bassAttachment;
    std::unique_ptr<APVTS::ComboBoxAttachment> keyAttachment, scaleAttachment;
    std::unique_ptr<APVTS::SliderAttachment> inversionAttachment, octaveAttachment,
                                             strumAttachment, humanizeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChordsmithAudioProcessorEditor)
};
