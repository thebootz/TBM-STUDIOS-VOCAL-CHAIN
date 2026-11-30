#include "PluginProcessor.h"
#include "PluginEditor.h"

TBMStudiosVocalChainAudioProcessor::TBMStudiosVocalChainAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "TBM_PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
TBMStudiosVocalChainAudioProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<AudioParameterFloat>("input", "Input", NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));
    p.add(std::make_unique<AudioParameterFloat>("brightness", "Brightness", NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    p.add(std::make_unique<AudioParameterFloat>("clarity", "Clarity", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f));
    p.add(std::make_unique<AudioParameterFloat>("body", "Body", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 50.0f));
    p.add(std::make_unique<AudioParameterFloat>("compress", "Compression", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 25.0f));
    p.add(std::make_unique<AudioParameterFloat>("deess", "De-esser", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 20.0f));
    p.add(std::make_unique<AudioParameterFloat>("reverb", "Reverb", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 10.0f));
    p.add(std::make_unique<AudioParameterFloat>("output", "Output", NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));
    p.add(std::make_unique<AudioParameterBool>("chain", "Chain Enabled", true));
    return p;
}

void TBMStudiosVocalChainAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) samplesPerBlock;
    spec.numChannels = (juce::uint32) getTotalNumOutputChannels();
    compressor.prepare(spec);
    compressor.setAttack(12.0f);
    compressor.setRelease(100.0f);
    compressor.setRatio(2.5f);
    compressor.setThreshold(-18.0f);
    reverb.prepare(spec);
    lowCut.prepare(spec);
    highCut.prepare(spec);
}

void TBMStudiosVocalChainAudioProcessor::releaseResources()
{
}

void TBMStudiosVocalChainAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear(ch, 0, buffer.getNumSamples());

    if (*parameters.getRawParameterValue("chain") < 0.5f)
        return;

    const auto inGain = juce::Decibels::decibelsToGain(*parameters.getRawParameterValue("input"));
    const auto outGain = juce::Decibels::decibelsToGain(*parameters.getRawParameterValue("output"));
    const auto comp = *parameters.getRawParameterValue("compress");
    const auto rv = *parameters.getRawParameterValue("reverb");

    buffer.applyGain(inGain);

    compressor.setThreshold(-8.0f - comp * 0.32f);
    compressor.setRatio(1.0f + comp * 0.045f);
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    compressor.process(context);

    juce::dsp::Reverb::Parameters rp;
    rp.roomSize = 0.15f + rv * 0.006f;
    rp.damping = 0.45f;
    rp.wetLevel = rv * 0.0035f;
    rp.dryLevel = 1.0f - rp.wetLevel;
    rp.width = 1.0f;
    reverb.setParameters(rp);
    reverb.process(context);

    buffer.applyGain(outGain);
}

juce::AudioProcessorEditor* TBMStudiosVocalChainAudioProcessor::createEditor()
{
    return new TBMStudiosVocalChainAudioProcessorEditor(*this);
}

void TBMStudiosVocalChainAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void TBMStudiosVocalChainAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TBMStudiosVocalChainAudioProcessor();
}
