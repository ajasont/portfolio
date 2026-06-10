#include "PluginProcessor.h"

#include "PluginEditor.h"

namespace param
{
constexpr auto chordType = "chordType";
constexpr auto smart     = "smart";
constexpr auto key       = "key";
constexpr auto scale     = "scale";
constexpr auto sevenths  = "sevenths";
constexpr auto inversion = "inversion";
constexpr auto octave    = "octave";
constexpr auto bass      = "bass";
constexpr auto strum     = "strum";
constexpr auto humanize  = "humanize";
} // namespace param

ChordsmithAudioProcessor::ChordsmithAudioProcessor()
    : AudioProcessor (BusesProperties()),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
    pending.reserve (256);
}

juce::AudioProcessorValueTreeState::ParameterLayout ChordsmithAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> params;

    StringArray typeNames;
    for (const auto& type : chords::types())
        typeNames.add (type.name);

    params.push_back (std::make_unique<AudioParameterChoice> (
        ParameterID { param::chordType, 1 }, "Chord", typeNames, 0));

    params.push_back (std::make_unique<AudioParameterBool> (
        ParameterID { param::smart, 1 }, "Scale Lock", false));

    params.push_back (std::make_unique<AudioParameterChoice> (
        ParameterID { param::key, 1 }, "Key",
        StringArray { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }, 0));

    params.push_back (std::make_unique<AudioParameterChoice> (
        ParameterID { param::scale, 1 }, "Scale", StringArray { "Major", "Minor" }, 0));

    params.push_back (std::make_unique<AudioParameterBool> (
        ParameterID { param::sevenths, 1 }, "Sevenths", false));

    params.push_back (std::make_unique<AudioParameterChoice> (
        ParameterID { param::inversion, 1 }, "Inversion",
        StringArray { "Root", "1st", "2nd", "3rd" }, 0));

    params.push_back (std::make_unique<AudioParameterInt> (
        ParameterID { param::octave, 1 }, "Octave", -2, 2, 0));

    params.push_back (std::make_unique<AudioParameterBool> (
        ParameterID { param::bass, 1 }, "Bass Note", false));

    params.push_back (std::make_unique<AudioParameterFloat> (
        ParameterID { param::strum, 1 }, "Strum",
        NormalisableRange<float> (0.0f, 120.0f, 1.0f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("ms")));

    params.push_back (std::make_unique<AudioParameterFloat> (
        ParameterID { param::humanize, 1 }, "Humanize",
        NormalisableRange<float> (0.0f, 100.0f, 1.0f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("%")));

    return { params.begin(), params.end() };
}

void ChordsmithAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    reset();
}

void ChordsmithAudioProcessor::reset()
{
    pending.clear();
    for (auto& channel : activeMap)
        for (auto& generated : channel)
            generated.clear();
    for (auto& channel : refCount)
        channel.fill (0);
    keyboardState.reset();
}

void ChordsmithAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                             juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    const int numSamples = buffer.getNumSamples();

    scratchBuffer.clear();
    auto& out = scratchBuffer;

    for (const auto metadata : midiMessages)
    {
        const auto message = metadata.getMessage();
        const int pos = metadata.samplePosition;

        if (message.isNoteOn())
        {
            handleNoteOn (out, message.getChannel(), message.getNoteNumber(),
                          message.getVelocity(), pos);
        }
        else if (message.isNoteOff())
        {
            handleNoteOff (out, message.getChannel(), message.getNoteNumber(), pos);
        }
        else
        {
            if (message.isAllNotesOff() || message.isAllSoundOff())
                killAllNotes (out, pos);
            out.addEvent (message, pos);
        }
    }

    // Flush strummed note-ons that come due inside this block. This runs
    // after the event loop so that a note-off arriving in the same block can
    // still cancel queued strum notes before they ever sound.
    for (auto it = pending.begin(); it != pending.end();)
    {
        if (it->samplesUntil < numSamples)
        {
            out.addEvent (it->message, (int) std::max<int64_t> (0, it->samplesUntil));
            it = pending.erase (it);
        }
        else
        {
            it->samplesUntil -= numSamples;
            ++it;
        }
    }

    midiMessages.swapWith (out);
    keyboardState.processNextMidiBuffer (midiMessages, 0, numSamples, false);
}

void ChordsmithAudioProcessor::handleNoteOn (juce::MidiBuffer& out, int channel,
                                             int note, juce::uint8 velocity, int samplePos)
{
    // Retrigger: release whatever this key generated last time.
    handleNoteOff (out, channel, note, samplePos);

    const bool  smart      = parameterValue (param::smart) > 0.5f;
    const int   typeIndex  = (int) parameterValue (param::chordType);
    const int   keyRoot    = (int) parameterValue (param::key);
    const bool  minorScale = parameterValue (param::scale) > 0.5f;
    const bool  sevenths   = parameterValue (param::sevenths) > 0.5f;
    const int   inversion  = (int) parameterValue (param::inversion);
    const int   octave     = (int) parameterValue (param::octave);
    const bool  bass       = parameterValue (param::bass) > 0.5f;
    const float strumMs    = parameterValue (param::strum);
    const float humanize   = parameterValue (param::humanize);

    const int playedRoot = note + octave * 12;
    auto notes = smart ? chords::buildDiatonic (playedRoot, keyRoot, minorScale, sevenths)
                       : chords::build (playedRoot, typeIndex);

    const int chordRoot = notes.front();
    {
        std::vector<int> intervals;
        intervals.reserve (notes.size());
        for (int n : notes)
            intervals.push_back (n - chordRoot);

        displayRoot.store (chordRoot);
        displaySuffix.store (smart ? chords::suffixForIntervals (intervals)
                                   : chords::types()[(size_t) typeIndex].suffix);
    }

    const int inv = std::min (inversion, (int) notes.size() - 1);
    for (int i = 0; i < inv; ++i)
        notes[(size_t) i] += 12;

    if (bass)
        notes.push_back (chordRoot - 12);

    std::sort (notes.begin(), notes.end());
    notes.erase (std::unique (notes.begin(), notes.end()), notes.end());
    notes.erase (std::remove_if (notes.begin(), notes.end(),
                                 [] (int n) { return n < 0 || n > 127; }),
                 notes.end());

    if (notes.empty())
        return;

    const auto strumSamples = (int64_t) (strumMs * 0.001 * currentSampleRate);
    auto& generated = activeMap[(size_t) (channel - 1)][(size_t) note];

    int index = 0;
    for (int outNote : notes)
    {
        float vel = (float) velocity / 127.0f;
        if (humanize > 0.0f)
            vel *= 1.0f - (humanize / 100.0f) * 0.5f * random.nextFloat();
        vel = juce::jlimit (0.05f, 1.0f, vel);

        generated.push_back (outNote);
        const bool startsSounding = refCount[(size_t) (channel - 1)][(size_t) outNote]++ == 0;

        if (startsSounding)
        {
            const auto message = juce::MidiMessage::noteOn (channel, outNote, vel);

            if (strumSamples == 0 || index == 0)
                out.addEvent (message, samplePos);
            else
                pending.push_back ({ (int64_t) samplePos + (int64_t) index * strumSamples,
                                     message, channel, note, outNote });
        }
        ++index;
    }
}

void ChordsmithAudioProcessor::handleNoteOff (juce::MidiBuffer& out, int channel,
                                              int note, int samplePos)
{
    auto& generated = activeMap[(size_t) (channel - 1)][(size_t) note];
    if (generated.empty())
        return;

    // Cancel queued strum notes from this key: they never sounded, so they
    // need no note-off, just an un-count and removal from the generated list.
    for (auto it = pending.begin(); it != pending.end();)
    {
        if (it->channel == channel && it->sourceNote == note)
        {
            auto& count = refCount[(size_t) (channel - 1)][(size_t) it->outNote];
            count = std::max (0, count - 1);

            const auto found = std::find (generated.begin(), generated.end(), it->outNote);
            if (found != generated.end())
                generated.erase (found);

            it = pending.erase (it);
        }
        else
        {
            ++it;
        }
    }

    for (int outNote : generated)
    {
        auto& count = refCount[(size_t) (channel - 1)][(size_t) outNote];
        count = std::max (0, count - 1);

        if (count == 0)
            out.addEvent (juce::MidiMessage::noteOff (channel, outNote), samplePos);
    }
    generated.clear();
}

void ChordsmithAudioProcessor::killAllNotes (juce::MidiBuffer& out, int samplePos)
{
    pending.clear();
    for (int channel = 0; channel < 16; ++channel)
    {
        for (int note = 0; note < 128; ++note)
        {
            if (refCount[(size_t) channel][(size_t) note] > 0)
                out.addEvent (juce::MidiMessage::noteOff (channel + 1, note), samplePos);
            refCount[(size_t) channel][(size_t) note] = 0;
            activeMap[(size_t) channel][(size_t) note].clear();
        }
    }
}

void ChordsmithAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void ChordsmithAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* ChordsmithAudioProcessor::createEditor()
{
    return new ChordsmithAudioProcessorEditor (*this);
}

// This creates new instances of the plugin.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ChordsmithAudioProcessor();
}
