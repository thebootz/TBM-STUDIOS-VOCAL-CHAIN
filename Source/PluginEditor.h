#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class TBMVocalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
};

class TBMStudiosVocalChainAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TBMStudiosVocalChainAudioProcessorEditor(TBMStudiosVocalChainAudioProcessor&);
    ~TBMStudiosVocalChainAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    using Attach = juce::AudioProcessorValueTreeState::SliderAttachment;
    TBMStudiosVocalChainAudioProcessor& processor;
    TBMVocalLookAndFeel look;
    juce::Slider brightness, clarity, body, input, compression, deesser, reverb, output;
    juce::Label lBrightness, lClarity, lBody, lInput, lCompression, lDeesser, lReverb, lOutput;
    juce::ToggleButton power { "ENCENDIDO" };
    std::unique_ptr<Attach> aBrightness, aClarity, aBody, aInput, aCompression, aDeesser, aReverb, aOutput;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> aPower;
    void setup(juce::Slider&, juce::Label&, const juce::String&);
    void panel(juce::Graphics&, juce::Rectangle<float>, const juce::String&, juce::Colour);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TBMStudiosVocalChainAudioProcessorEditor)
};
