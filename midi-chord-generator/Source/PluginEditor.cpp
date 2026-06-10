#include "PluginEditor.h"

namespace
{
constexpr int editorWidth = 780;
constexpr int editorHeight = 560;
constexpr int margin = 16;
constexpr int gridColumns = 3;
constexpr int lowestKey = 36;  // C2
constexpr int highestKey = 96; // C7
} // namespace

ChordsmithAudioProcessorEditor::ChordsmithAudioProcessorEditor (ChordsmithAudioProcessor& p)
    : AudioProcessorEditor (&p),
      processor (p),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&lookAndFeel);

    titleLabel.setText ("Chordsmith", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (26.0f, juce::Font::bold)));
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText ("MIDI CHORD GENERATOR", juce::dontSendNotification);
    subtitleLabel.setFont (juce::Font (juce::FontOptions (11.0f)));
    subtitleLabel.setColour (juce::Label::textColourId, ChordsmithLookAndFeel::textDim);
    addAndMakeVisible (subtitleLabel);

    chordDisplayLabel.setText ("--", juce::dontSendNotification);
    chordDisplayLabel.setFont (juce::Font (juce::FontOptions (24.0f, juce::Font::bold)));
    chordDisplayLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (chordDisplayLabel);

    auto setupSectionLabel = [this] (juce::Label& label, const juce::String& text)
    {
        label.setText (text, juce::dontSendNotification);
        label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        label.setColour (juce::Label::textColourId, ChordsmithLookAndFeel::textDim);
        addAndMakeVisible (label);
    };
    setupSectionLabel (chordSectionLabel, "CHORD");
    setupSectionLabel (scaleSectionLabel, "SCALE LOCK");
    setupSectionLabel (performSectionLabel, "PERFORM");

    // Chord type grid: behaves like a radio group driven by the choice param.
    const auto& types = chords::types();
    auto* chordParam = processor.apvts.getParameter ("chordType");
    for (int i = 0; i < (int) types.size(); ++i)
    {
        auto* button = chordButtons.add (new juce::TextButton (types[(size_t) i].name));
        button->onClick = [chordParam, i]
        {
            chordParam->beginChangeGesture();
            chordParam->setValueNotifyingHost (chordParam->convertTo0to1 ((float) i));
            chordParam->endChangeGesture();
        };
        addAndMakeVisible (button);
    }

    addAndMakeVisible (smartToggle);
    addAndMakeVisible (seventhsToggle);
    addAndMakeVisible (bassToggle);

    keyBox.addItemList ({ "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 1);
    addAndMakeVisible (keyBox);
    scaleBox.addItemList ({ "Major", "Minor" }, 1);
    addAndMakeVisible (scaleBox);

    setupKnob (inversionSlider, inversionLabel, "INVERSION");
    setupKnob (octaveSlider, octaveLabel, "OCTAVE");
    setupKnob (strumSlider, strumLabel, "STRUM");
    setupKnob (humanizeSlider, humanizeLabel, "HUMANIZE");

    keyboard.setAvailableRange (lowestKey, highestKey);
    keyboard.setScrollButtonsVisible (false);
    keyboard.setInterceptsMouseClicks (false, false); // display only
    keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId,
                        juce::Colour (0xffdfe2ec));
    keyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId,
                        juce::Colour (0xff202437));
    keyboard.setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId,
                        juce::Colour (0xff394056));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId,
                        ChordsmithLookAndFeel::accent.withAlpha (0.85f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId,
                        juce::Colours::transparentBlack);
    addAndMakeVisible (keyboard);

    auto& apvts = processor.apvts;
    smartAttachment     = std::make_unique<APVTS::ButtonAttachment> (apvts, "smart", smartToggle);
    seventhsAttachment  = std::make_unique<APVTS::ButtonAttachment> (apvts, "sevenths", seventhsToggle);
    bassAttachment      = std::make_unique<APVTS::ButtonAttachment> (apvts, "bass", bassToggle);
    keyAttachment       = std::make_unique<APVTS::ComboBoxAttachment> (apvts, "key", keyBox);
    scaleAttachment     = std::make_unique<APVTS::ComboBoxAttachment> (apvts, "scale", scaleBox);
    inversionAttachment = std::make_unique<APVTS::SliderAttachment> (apvts, "inversion", inversionSlider);
    octaveAttachment    = std::make_unique<APVTS::SliderAttachment> (apvts, "octave", octaveSlider);
    strumAttachment     = std::make_unique<APVTS::SliderAttachment> (apvts, "strum", strumSlider);
    humanizeAttachment  = std::make_unique<APVTS::SliderAttachment> (apvts, "humanize", humanizeSlider);

    setSize (editorWidth, editorHeight);
    startTimerHz (30);
}

ChordsmithAudioProcessorEditor::~ChordsmithAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

juce::Slider& ChordsmithAudioProcessorEditor::setupKnob (juce::Slider& slider,
                                                         juce::Label& label,
                                                         const juce::String& name)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    slider.setColour (juce::Slider::textBoxTextColourId, ChordsmithLookAndFeel::textDim);
    addAndMakeVisible (slider);

    label.setText (name, juce::dontSendNotification);
    label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, ChordsmithLookAndFeel::textDim);
    label.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (label);
    return slider;
}

void ChordsmithAudioProcessorEditor::timerCallback()
{
    const int typeIndex = (int) processor.apvts.getRawParameterValue ("chordType")->load();
    const bool smart = processor.apvts.getRawParameterValue ("smart")->load() > 0.5f;

    for (int i = 0; i < chordButtons.size(); ++i)
    {
        chordButtons[i]->setToggleState (i == typeIndex, juce::dontSendNotification);
        chordButtons[i]->setEnabled (! smart);
        chordButtons[i]->setAlpha (smart ? 0.4f : 1.0f);
    }
    keyBox.setEnabled (smart);
    scaleBox.setEnabled (smart);
    seventhsToggle.setEnabled (smart);

    const int root = processor.displayRoot.load();
    if (root >= 0)
    {
        const char* suffix = processor.displaySuffix.load();
        chordDisplayLabel.setText (juce::String (chords::noteName (root))
                                       + (suffix != nullptr ? suffix : ""),
                                   juce::dontSendNotification);
    }
}

void ChordsmithAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill (juce::ColourGradient (ChordsmithLookAndFeel::background.brighter (0.06f),
                                             bounds.getX(), bounds.getY(),
                                             ChordsmithLookAndFeel::background,
                                             bounds.getX(), bounds.getBottom(), false));
    g.fillAll();

    g.setColour (ChordsmithLookAndFeel::panel);
    g.fillRoundedRectangle (chordPanelArea.toFloat(), 12.0f);
    g.fillRoundedRectangle (controlPanelArea.toFloat(), 12.0f);

    // Chord readout pill in the header.
    g.setColour (ChordsmithLookAndFeel::panel);
    g.fillRoundedRectangle (chordDisplayArea.toFloat(), 12.0f);
    g.setGradientFill (juce::ColourGradient (ChordsmithLookAndFeel::accent,
                                             (float) chordDisplayArea.getX(),
                                             (float) chordDisplayArea.getBottom(),
                                             ChordsmithLookAndFeel::accentAlt,
                                             (float) chordDisplayArea.getRight(),
                                             (float) chordDisplayArea.getY(), false));
    g.drawRoundedRectangle (chordDisplayArea.toFloat().reduced (1.0f), 12.0f, 1.5f);

    // Frame around the keyboard.
    g.setColour (ChordsmithLookAndFeel::panel);
    g.fillRoundedRectangle (keyboardArea.expanded (6).toFloat(), 10.0f);
}

void ChordsmithAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (margin);

    headerArea = area.removeFromTop (56);
    auto titleArea = headerArea;
    titleLabel.setBounds (titleArea.removeFromTop (32));
    subtitleLabel.setBounds (titleArea);
    chordDisplayArea = headerArea.removeFromRight (180).reduced (0, 2);
    chordDisplayLabel.setBounds (chordDisplayArea);

    area.removeFromTop (margin / 2);

    keyboardArea = area.removeFromBottom (88).reduced (6, 0);
    keyboard.setBounds (keyboardArea);
    const int whiteKeys = 36; // C2..C7 inclusive
    keyboard.setKeyWidth ((float) keyboardArea.getWidth() / (float) whiteKeys);
    area.removeFromBottom (margin);

    // Left: chord grid. Right: scale lock + performance controls.
    chordPanelArea = area.removeFromLeft (340);
    area.removeFromLeft (margin / 2);
    controlPanelArea = area;

    auto grid = chordPanelArea.reduced (14);
    chordSectionLabel.setBounds (grid.removeFromTop (18));
    grid.removeFromTop (6);
    const int rows = (chordButtons.size() + gridColumns - 1) / gridColumns;
    const int gap = 8;
    const int cellW = (grid.getWidth() - gap * (gridColumns - 1)) / gridColumns;
    const int cellH = (grid.getHeight() - gap * (rows - 1)) / rows;
    for (int i = 0; i < chordButtons.size(); ++i)
    {
        const int row = i / gridColumns;
        const int col = i % gridColumns;
        chordButtons[i]->setBounds (grid.getX() + col * (cellW + gap),
                                    grid.getY() + row * (cellH + gap),
                                    cellW, cellH);
    }

    auto controls = controlPanelArea.reduced (14);

    scaleSectionLabel.setBounds (controls.removeFromTop (18));
    controls.removeFromTop (6);
    auto scaleRow = controls.removeFromTop (32);
    smartToggle.setBounds (scaleRow.removeFromLeft (120));
    scaleRow.removeFromLeft (8);
    keyBox.setBounds (scaleRow.removeFromLeft (76));
    scaleRow.removeFromLeft (8);
    scaleBox.setBounds (scaleRow.removeFromLeft (96));
    scaleRow.removeFromLeft (8);
    seventhsToggle.setBounds (scaleRow);

    controls.removeFromTop (18);
    performSectionLabel.setBounds (controls.removeFromTop (18));
    controls.removeFromTop (6);

    auto bassRow = controls.removeFromBottom (30);
    bassToggle.setBounds (bassRow.removeFromLeft (140));

    juce::Slider* sliders[] = { &inversionSlider, &octaveSlider, &strumSlider, &humanizeSlider };
    juce::Label* labels[] = { &inversionLabel, &octaveLabel, &strumLabel, &humanizeLabel };
    const int knobW = controls.getWidth() / 4;
    for (int i = 0; i < 4; ++i)
    {
        auto cell = controls.withWidth (knobW).withX (controls.getX() + i * knobW);
        labels[i]->setBounds (cell.removeFromTop (16));
        sliders[i]->setBounds (cell.reduced (2));
    }
}
