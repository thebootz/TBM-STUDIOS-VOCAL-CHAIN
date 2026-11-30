#include "PluginEditor.h"
using namespace juce;

namespace {
const Colour BG(0xff090610), CARD(0xff171020), PURPLE(0xff9b5cff),
             VIOLET(0xffc084fc), WHITE(0xfff0e8ff), MUTED(0xffa99ab9),
             CYAN(0xff54d6e8), GOLD(0xffe8ce62), GREEN(0xff4bd6ad);
}

void TBMVocalLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int w, int h,
    float pos, float start, float end, Slider&)
{
    auto r = Rectangle<float>((float)x, (float)y, (float)w, (float)h).reduced(9);
    float d = jmin(r.getWidth(), r.getHeight()) - 12.0f;
    auto dial = Rectangle<float>(d, d).withCentre(r.getCentre());
    float cx = dial.getCentreX(), cy = dial.getCentreY(), radius = d * 0.5f;
    float angle = start + pos * (end - start);

    g.setColour(Colour(0x559b5cff)); g.fillEllipse(dial.expanded(5));
    g.setColour(Colour(0xff3b2850)); g.fillEllipse(dial);
    g.setGradientFill(ColourGradient(Colour(0xffe9e0f0), dial.getX(), dial.getY(),
                                     Colour(0xff6f647b), dial.getRight(), dial.getBottom(), false));
    g.fillEllipse(dial.reduced(4));
    g.setColour(Colour(0xff21172d)); g.fillEllipse(dial.reduced(10));

    Path arc;
    arc.addCentredArc(cx, cy, radius - 1, radius - 1, 0, start, end, true);
    g.setColour(Colour(0xff49345e));
    g.strokePath(arc, PathStrokeType(5, PathStrokeType::curved, PathStrokeType::rounded));
    Path value;
    value.addCentredArc(cx, cy, radius - 1, radius - 1, 0, start, angle, true);
    g.setColour(PURPLE);
    g.strokePath(value, PathStrokeType(5, PathStrokeType::curved, PathStrokeType::rounded));

    float px = cx + std::sin(angle) * radius * 0.48f;
    float py = cy - std::cos(angle) * radius * 0.48f;
    g.setColour(WHITE); g.drawLine(cx, cy, px, py, 3);
    g.setColour(VIOLET); g.fillEllipse(cx - 3, cy - 3, 6, 6);
}

TBMStudiosVocalChainAudioProcessorEditor::TBMStudiosVocalChainAudioProcessorEditor(
    TBMStudiosVocalChainAudioProcessor& p) : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&look);
    setSize(900, 620);
    setup(brightness, lBrightness, "BRILLO");
    setup(clarity, lClarity, "CLARIDAD");
    setup(body, lBody, "CUERPO");
    setup(input, lInput, "NIVELAR");
    setup(compression, lCompression, "TEXTURA");
    setup(deesser, lDeesser, "LIMPIAR");
    setup(reverb, lReverb, "ESPACIO");
    setup(output, lOutput, "INTENSIDAD");

    auto& v = p.parameters;
    aBrightness = std::make_unique<Attach>(v, "brightness", brightness);
    aClarity = std::make_unique<Attach>(v, "clarity", clarity);
    aBody = std::make_unique<Attach>(v, "body", body);
    aInput = std::make_unique<Attach>(v, "input", input);
    aCompression = std::make_unique<Attach>(v, "compress", compression);
    aDeesser = std::make_unique<Attach>(v, "deess", deesser);
    aReverb = std::make_unique<Attach>(v, "reverb", reverb);
    aOutput = std::make_unique<Attach>(v, "output", output);
    power.setColour(ToggleButton::textColourId, WHITE);
    addAndMakeVisible(power);
    aPower = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(v, "chain", power);
}

TBMStudiosVocalChainAudioProcessorEditor::~TBMStudiosVocalChainAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void TBMStudiosVocalChainAudioProcessorEditor::setup(Slider& s, Label& l, const String& name)
{
    s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(Slider::TextBoxBelow, false, 55, 15);
    s.setColour(Slider::textBoxTextColourId, WHITE);
    s.setColour(Slider::textBoxBackgroundColourId, Colour(0xff100a19));
    s.setColour(Slider::textBoxOutlineColourId, Colours::transparentBlack);
    s.setLookAndFeel(&look);
    addAndMakeVisible(s);
    l.setText(name, dontSendNotification);
    l.setJustificationType(Justification::centred);
    l.setColour(Label::textColourId, WHITE);
    l.setFont(FontOptions(10.0f, Font::bold));
    addAndMakeVisible(l);
}

void TBMStudiosVocalChainAudioProcessorEditor::panel(Graphics& g, Rectangle<float> r,
    const String& name, Colour accent)
{
    g.setColour(Colour(0x77000000)); g.fillRoundedRectangle(r.translated(0, 3), 13);
    g.setGradientFill(ColourGradient(Colour(0xff21172d), r.getX(), r.getY(),
                                     CARD, r.getRight(), r.getBottom(), false));
    g.fillRoundedRectangle(r, 13);
    g.setColour(Colour(0xff49335e)); g.drawRoundedRectangle(r, 13, 1.4f);
    auto tag = r.withHeight(24).reduced(12, 4);
    g.setColour(accent.withAlpha(0.2f)); g.fillRoundedRectangle(tag, 8);
    g.setColour(accent); g.drawRoundedRectangle(tag, 8, 1);
    g.setFont(FontOptions(10.0f, Font::bold));
    g.drawText(name, tag, Justification::centred);
}

void TBMStudiosVocalChainAudioProcessorEditor::paint(Graphics& g)
{
    g.fillAll(BG);
    g.setGradientFill(ColourGradient(Colour(0xff251039), 0, 0, BG, 900, 620, false));
    g.fillRect(getLocalBounds());
    g.setColour(Colour(0x229b5cff)); g.fillEllipse(-100, -100, 390, 260);
    g.setColour(Colour(0x227c3aed)); g.fillEllipse(650, 390, 340, 280);

    g.setColour(VIOLET); g.setFont(FontOptions(24, Font::bold));
    g.drawText("TBM", 22, 12, 62, 32, Justification::left);
    g.setColour(WHITE); g.setFont(FontOptions(17));
    g.drawText("STUDIOS  /  VOCAL CHAIN", 88, 17, 360, 24, Justification::left);
    g.setColour(MUTED); g.setFont(FontOptions(9, Font::bold));
    g.drawText("PROFESSIONAL VOCAL PROCESSING", 24, 48, 330, 16, Justification::left);
    g.setColour(Colour(0xff60427a)); g.drawLine(22, 72, 878, 72, 1);

    const String names[] = { "AFINACIÓN", "CADENA", "DOBLE", "ECO", "ESPACIO" };
    const String subs[] = { "PITCH", "VOCAL FX", "DOUBLER", "DELAY", "REVERB" };
    for (int i = 0; i < 5; ++i) {
        Rectangle<float> r(22 + i * 173.0f, 84, 164, 62);
        g.setColour(i == 1 ? Colour(0xff302044) : Colour(0xff191321));
        g.fillRoundedRectangle(r, 11);
        g.setColour(i == 1 ? VIOLET : Colour(0xff51445e));
        g.drawRoundedRectangle(r, 11, 1.4f);
        g.setColour(WHITE); g.setFont(FontOptions(10.5f, Font::bold));
        g.drawText(names[i], r.withTrimmedTop(10).withHeight(18), Justification::centred);
        g.setColour(MUTED); g.setFont(FontOptions(8.5f));
        g.drawText(subs[i], r.withTrimmedTop(31).withHeight(14), Justification::centred);
        g.setColour(i == 1 || i == 4 ? GREEN : Colour(0xff554b5c));
        g.fillEllipse(r.getRight() - 15, r.getBottom() - 15, 7, 7);
    }

    panel(g, {22, 160, 510, 190}, "VOZ", CYAN);
    panel(g, {544, 160, 334, 190}, "ANALIZADOR", GOLD);
    panel(g, {22, 365, 205, 174}, "CONTROL", CYAN);
    panel(g, {239, 365, 205, 174}, "TEXTURA", GOLD);
    panel(g, {456, 365, 205, 174}, "ESES", GREEN);
    panel(g, {673, 365, 205, 174}, "FINAL", CYAN);

    // Analyzer display placeholder: grid and spectrum-style bars; live FFT is a later DSP task.
    Rectangle<float> a(563, 203, 296, 126);
    g.setColour(Colour(0xff0d0b12)); g.fillRoundedRectangle(a, 7);
    g.setColour(Colour(0xff33283e));
    for (int i=1; i<5; ++i) g.drawHorizontalLine((int)(a.getY()+i*25), a.getX(), a.getRight());
    for (int i=1; i<8; ++i) g.drawVerticalLine((int)(a.getX()+i*37), a.getY(), a.getBottom());
    const float heights[] = {18,27,40,53,62,48,37,50,65,56,42,30,23,32,20,13,9,7};
    for (int i=0; i<18; ++i) {
        g.setColour(PURPLE.withAlpha(0.72f));
        g.fillRoundedRectangle(575+i*15, a.getBottom()-heights[i]-5, 8, heights[i], 2);
    }
    g.setColour(MUTED); g.setFont(FontOptions(8.5f));
    g.drawText("100", 580, 330, 35, 12, Justification::left);
    g.drawText("1K", 696, 330, 30, 12, Justification::centred);
    g.drawText("10K", 820, 330, 35, 12, Justification::right);

    g.setColour(Colour(0xff21172d)); g.fillRoundedRectangle(22, 553, 856, 48, 11);
    g.setColour(Colour(0xff60427a)); g.drawRoundedRectangle(22, 553, 856, 48, 11, 1.2f);
    g.setColour(MUTED); g.setFont(FontOptions(9.5f, Font::bold));
    g.drawText("TBM STUDIOS  •  VOCAL CHAIN", 40, 568, 300, 18, Justification::left);
    g.setColour(VIOLET); g.drawText("VST3  |  64-BIT", 730, 568, 125, 18, Justification::right);
}

void TBMStudiosVocalChainAudioProcessorEditor::resized()
{
    brightness.setBounds(63, 196, 115, 110); lBrightness.setBounds(63, 307, 115, 18);
    clarity.setBounds(220, 196, 115, 110); lClarity.setBounds(220, 307, 115, 18);
    body.setBounds(377, 196, 115, 110); lBody.setBounds(377, 307, 115, 18);

    input.setBounds(56, 405, 112, 98); lInput.setBounds(56, 505, 112, 17);
    compression.setBounds(285, 405, 112, 98); lCompression.setBounds(285, 505, 112, 17);
    deesser.setBounds(502, 405, 112, 98); lDeesser.setBounds(502, 505, 112, 17);
    reverb.setBounds(686, 405, 95, 98); lReverb.setBounds(686, 505, 95, 17);
    output.setBounds(777, 405, 88, 98); lOutput.setBounds(777, 505, 88, 17);
    power.setBounds(735, 22, 130, 30);
}
