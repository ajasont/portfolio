#pragma once

#include <JuceHeader.h>

#include <array>
#include <atomic>
#include <vector>

#include "ChordEngine.h"

// MIDI-effect processor: turns single incoming notes into full chords.
// No audio is produced; the audio buffer is passed through silent so the
// plugin can run in Logic Pro's MIDI FX slot (kAudioUnitType_MIDIProcessor).
class ChordsmithAudioProcessor : public juce::AudioProcessor
{
public:
    ChordsmithAudioProcessor();
    ~ChordsmithAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override { return true; }
    using AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void reset() override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // Mirrors the generated MIDI so the editor's keyboard lights up.
    juce::MidiKeyboardState keyboardState;

    // Last generated chord, for the editor's readout. Root is a MIDI note
    // number, -1 means nothing played yet. Suffix points at a string literal.
    std::atomic<int> displayRoot { -1 };
    std::atomic<const char*> displaySuffix { nullptr };

private:
    struct PendingNote
    {
        int64_t samplesUntil;       // delay remaining relative to block start
        juce::MidiMessage message;
        int channel;                // 1-based, matches the source note-on
        int sourceNote;
        int outNote;
    };

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void handleNoteOn (juce::MidiBuffer& out, int channel, int note,
                       juce::uint8 velocity, int samplePos);
    void handleNoteOff (juce::MidiBuffer& out, int channel, int note, int samplePos);
    void killAllNotes (juce::MidiBuffer& out, int samplePos);

    float parameterValue (const char* paramID) const
    {
        return apvts.getRawParameterValue (paramID)->load();
    }

    // Strummed note-ons that fall beyond the current block.
    std::vector<PendingNote> pending;

    // Generated output notes per (channel, source note), so a key release
    // turns off exactly the chord that key created.
    std::array<std::array<std::vector<int>, 128>, 16> activeMap;

    // How many held source keys are currently sounding each output note.
    // A note-off is only sent when the count drops to zero, so overlapping
    // chords that share tones never cut each other off.
    std::array<std::array<int, 128>, 16> refCount {};

    juce::MidiBuffer scratchBuffer;
    double currentSampleRate = 44100.0;
    juce::Random random;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChordsmithAudioProcessor)
};
