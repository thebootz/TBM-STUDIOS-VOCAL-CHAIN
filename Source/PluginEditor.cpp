#include "PluginEditor.h"

using namespace juce;

TBMStudiosVocalChainAudioProcessorEditor::TBMStudiosVocalChainAudioProcessorEditor(
    TBMStudiosVocalChainAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p),
      enabledA(p.parameters, "chain", enabled)
{
    setSize(900, 620);
    auto setup = [this](Slider& s, const String& id) {
        styleKnob(s);
        addAndMakeVisible(s);
    };
    setup(input, "input"); setup(brightness, "brightness"); setup(clarity, "clarity");
    setup(body, "body"); setup(compression, "compress"); setup(deesser, "deess");
    setup(reverb, "reverb"); setup(output, "output");

    inputA = std::make_unique<SliderAttachment>(p.parameters, "input", input);
    brightnessA = std::make_unique<SliderAttachment>(p.parameters, "brightness", brightness);
    clarityA = std::make_unique<SliderAttachment>(p.parameters, "clarity", clarity);
    bodyA = std::make_unique<SliderAttachment>(p.parameters, "body", body);
    compressionA = std::make_unique<SliderAttachment>(p.parameters, "compress", compression);
    deesserA = std::make_unique<SliderAttachment>(p.parameters, "deess", deesser);
    reverbA = std::make_unique<SliderAttachment>(p.parameters, "reverb", reverb);
    outputA = std::make_unique<SliderAttachment>(p.parameters, "output", output);

    enabled.setColour(ToggleButton::textColourId, Colours::white);
    enabled.setColour(ToggleButton::tickColourId, Colour(0xffbd75ff));
    addAndMakeVisible(enabled);
}

void TBMStudiosVocalChainAudioProcessorEditor::styleKnob(Slider& s)
{
    s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(Slider::TextBoxBelow, false, 72, 18);
    s.setColour(Slider::rotarySliderFillColourId, Colour(0xffa855f7));
    s.setColour(Slider::rotarySliderOutlineColourId, Colour(0xff38234f));
    s.setColour(Slider::thumbColourId, Colour(0xfff0d9ff));
    s.setColour(Slider::textBoxTextColourId, Colours::white);
    s.setColour(Slider::textBoxOutlineColourId, Colour(0x00000000));
    s.setColour(Slider::textBoxBackgroundColourId, Colour(0xff1b1028));
}

void TBMStudiosVocalChainAudioProcessorEditor::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.fillAll(Colour(0xff090610));
    g.setGradientFill(ColourGradient(Colour(0xff241039), 0, 0,
        Colour(0xff090610), (float)getWidth(), (float)getHeight(), false));
    g.fillRoundedRectangle(bounds.reduced(8), 18.0f);

    // Subtle galactic glow
    g.setColour(Colour(0x338b5cf6));
    g.fillEllipse(-100, -120, 430, 330);
    g.setColour(Colour(0x227c3aed));
    g.fillEllipse(570, 350, 430, 360);

    g.setColour(Colour(0xffeadcff));
    g.setFont(Font(27.0f, Font::bold));
    g.drawText("TBM STUDIOS", 28, 18, 360, 38, Justification::left);
    g.setColour(Colour(0xffc084fc));
    g.setFont(Font(13.0f, Font::bold));
    g.drawText("VOCAL CHAIN  /  PROFESSIONAL VOCAL PROCESSING", 30, 55, 520, 22, Justification::left);

    auto panel = [&g](Rectangle<float> r, const String& name) {
        g.setColour(Colour(0xff171020));
        g.fillRoundedRectangle(r, 15.0f);
        g.setColour(Colour(0xff573579));
        g.drawRoundedRectangle(r, 15.0f, 1.4f);
        g.setColour(Colour(0xffd8b4fe));
        g.setFont(Font(14.0f, Font::bold));
        g.drawText(name, r.toNearestInt().removeFromTop(28).reduced(14, 3), Justification::left);
    };

    panel({22, 96, 856, 188}, "VOICE  /  TONAL SHAPING");
    panel({22, 300, 420, 205}, "DYNAMICS  /  CONTROL");
    panel({458, 300, 420, 205}, "SPACE  /  FINAL");
    panel({22, 520, 856, 76}, "OUTPUT  /  MASTER");
    g.setColour(Colour(0xffa855f7));
    g.drawLine(30, 88, 870, 88, 1.0f);
}

void TBMStudiosVocalChainAudioProcessorEditor::addKnob(
    Graphics& g, Slider& s, const String& name, Rectangle<int> area)
{
    g.setColour(Colour(0xffeadcff));
    g.setFont(Font(11.0f, Font::bold));
    g.drawText(name, area.removeFromBottom(18), Justification::centred);
}

void TBMStudiosVocalChainAudioProcessorEditor::resized()
{
    brightness.setBounds(45, 132, 145, 130);
    clarity.setBounds(210, 132, 145, 130);
    body.setBounds(375, 132, 145, 130);

    input.setBounds(48, 345, 110, 125);
    compression.setBounds(170, 345, 110, 125);
    deesser.setBounds(292, 345, 110, 125);

    reverb.setBounds(490, 345, 125, 125);
    output.setBounds(650, 345, 125, 125);

    enabled.setBounds(720, 28, 145, 34);
}
