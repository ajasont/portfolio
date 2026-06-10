#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
juce::String formatDb (float v, int)      { return juce::String (v, 1) + " dB"; }
juce::String formatMs (float v, int)      { return v < 10.0f ? juce::String (v, 1) + " ms" : juce::String (juce::roundToInt (v)) + " ms"; }
juce::String formatRatio (float v, int)   { return juce::String (v, 1) + ":1"; }
juce::String formatPercent (float v, int) { return juce::String (juce::roundToInt (v)) + " %"; }
} // namespace

VelvetCompProcessor::VelvetCompProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout VelvetCompProcessor::createParameterLayout()
{
    using FloatParam = juce::AudioParameterFloat;
    using Attrs      = juce::AudioParameterFloatAttributes;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "threshold", 1 }, "Threshold",
        juce::NormalisableRange<float> (-60.0f, 0.0f, 0.1f), -18.0f,
        Attrs().withStringFromValueFunction (formatDb)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "ratio", 1 }, "Ratio",
        juce::NormalisableRange<float> (1.0f, 20.0f, 0.1f, 0.5f), 4.0f,
        Attrs().withStringFromValueFunction (formatRatio)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "attack", 1 }, "Attack",
        juce::NormalisableRange<float> (0.1f, 100.0f, 0.1f, 0.35f), 10.0f,
        Attrs().withStringFromValueFunction (formatMs)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "release", 1 }, "Release",
        juce::NormalisableRange<float> (10.0f, 1000.0f, 1.0f, 0.35f), 120.0f,
        Attrs().withStringFromValueFunction (formatMs)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "knee", 1 }, "Knee",
        juce::NormalisableRange<float> (0.0f, 18.0f, 0.1f), 6.0f,
        Attrs().withStringFromValueFunction (formatDb)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "makeup", 1 }, "Makeup",
        juce::NormalisableRange<float> (0.0f, 24.0f, 0.1f), 0.0f,
        Attrs().withStringFromValueFunction (formatDb)));

    layout.add (std::make_unique<FloatParam> (
        juce::ParameterID { "mix", 1 }, "Mix",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f), 100.0f,
        Attrs().withStringFromValueFunction (formatPercent)));

    return layout;
}

void VelvetCompProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
}

bool VelvetCompProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return out == layouts.getMainInputChannelSet();
}

void VelvetCompProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    velvet::CompressorParams p;
    p.thresholdDb = apvts.getRawParameterValue ("threshold")->load();
    p.ratio       = apvts.getRawParameterValue ("ratio")->load();
    p.attackMs    = apvts.getRawParameterValue ("attack")->load();
    p.releaseMs   = apvts.getRawParameterValue ("release")->load();
    p.kneeDb      = apvts.getRawParameterValue ("knee")->load();
    p.makeupDb    = apvts.getRawParameterValue ("makeup")->load();
    p.mix         = apvts.getRawParameterValue ("mix")->load() * 0.01f;
    engine.setParams (p);

    float* left  = buffer.getWritePointer (0);
    float* right = getTotalNumInputChannels() > 1 ? buffer.getWritePointer (1) : nullptr;
    engine.process (left, right, buffer.getNumSamples());

    gainReductionDb.store (engine.getGainReductionDb());
}

juce::AudioProcessorEditor* VelvetCompProcessor::createEditor()
{
    return new VelvetCompEditor (*this);
}

void VelvetCompProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void VelvetCompProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VelvetCompProcessor();
}
