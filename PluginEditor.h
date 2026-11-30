#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class TBMStudiosVocalChainAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TBMStudiosVocalChainAudioProcessorEditor(TBMStudiosVocalChainAudioProcessor&);
    ~TBMStudiosVocalChainAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    TBMStudiosVocalChainAudioProcessor& audioProcessor;

    juce::Slider input, brightness, clarity, body, compression, deesser, reverb, output;
    juce::ToggleButton enabled { "CHAIN ON" };
    juce::Label title, subtitle;
    std::unique_ptr<SliderAttachment> inputA, brightnessA, clarityA, bodyA,
        compressionA, deesserA, reverbA, outputA;
    juce::AudioProcessorValueTreeState::ButtonAttachment enabledA;

    void styleKnob(juce::Slider&);
    void addKnob(juce::Graphics&, juce::Slider&, const juce::String&, juce::Rectangle<int>);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TBMStudiosVocalChainAudioProcessorEditor)
};
