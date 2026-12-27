#include "PluginEditor.h"
// Diseno base 1000 x 520, escalado completo.
KoblackEditor::KoblackEditor (KoblackProcessor& p) : AudioProcessorEditor (p), proc (p) {
    setLookAndFeel (&look);
    const char* ids[N] = { "pitch", "filter", "drive", "chorus", "phaser", "delay", "reverb", "width", "mix", "master" };
    addAndMakeVisible (content);
    content.setInterceptsMouseClicks (false, true);
    for (int i = 0; i < N; ++i) {
        knobs[i].setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        knobs[i].setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 18);
        links[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.params, ids[i], knobs[i]);
        names[i].setText (juce::String (ids[i]).toUpperCase(), juce::dontSendNotification);
        names[i].setJustificationType (juce::Justification::centred);
        knobs[i].setBounds (i * 98 + 12, 130, 94, 105);
        names[i].setBounds (i * 98 + 12, 236, 94, 20);
        content.addAndMakeVisible (knobs[i]); content.addAndMakeVisible (names[i]);
    }
    juce::TextButton* buttons[] = { &open, &play, &stop, &loop };
    for (int i = 0; i < 4; ++i) {
        buttons[i]->setBounds (24 + i * 150, 462, 138, 36);
        content.addAndMakeVisible (buttons[i]);
    }
    loop.setClickingTogglesState (true);
    loop.setToggleState (proc.player.loop, juce::dontSendNotification);
    loop.onClick = [this] { proc.player.loop = loop.getToggleState(); };
    play.onClick = [this] { proc.player.play(); };
    stop.onClick = [this] { proc.player.stop(); };
    open.onClick = [this] {
        chooser = std::make_unique<juce::FileChooser> ("Cargar sample", juce::File(), "*.wav;*.aif;*.aiff;*.flac;*.ogg");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this] (const juce::FileChooser& c) { if (c.getResult().existsAsFile()) load (c.getResult()); });
    };
    setResizable (true, true);
    setResizeLimits (750, 390, 1500, 780);
    getConstrainer()->setFixedAspectRatio (1000.0 / 520.0);
    setSize (1000, 520);
    startTimerHz (20);
}
void KoblackEditor::load (const juce::File& f) {
    status = proc.loadSample (f) ? f.getFileName() : "No se pudo leer: " + f.getFileName();
    repaint();
}
void KoblackEditor::resized() {
    content.setBounds (0, 0, 1000, 520);
    content.setTransform (juce::AffineTransform::scale ((float) getWidth() / 1000.0f));
}
void KoblackEditor::paint (juce::Graphics& g) {
    g.fillAll (juce::Colours::black);
    g.addTransform (juce::AffineTransform::scale ((float) getWidth() / 1000.0f));
    for (auto r : { juce::Rectangle<float> (8, 8, 984, 108), juce::Rectangle<float> (8, 124, 984, 140),
                    juce::Rectangle<float> (8, 274, 984, 238) }) {
        g.setGradientFill ({ juce::Colour (0xff24040a), r.getTopLeft(), juce::Colour (0xff050506), r.getBottomLeft(), false });
        g.fillRoundedRectangle (r, 12);
        g.setColour (look.red.withAlpha (0.25f)); g.drawRoundedRectangle (r, 12, 6);
        g.setColour (look.red); g.drawRoundedRectangle (r, 12, 1.5f);
    }
    juce::Path crown;
    crown.startNewSubPath (474, 36); crown.lineTo (470, 16); crown.lineTo (486, 27); crown.lineTo (500, 12);
    crown.lineTo (514, 27); crown.lineTo (530, 16); crown.lineTo (526, 36); crown.closeSubPath();
    g.setColour (look.red); g.fillPath (crown);
    g.setGradientFill ({ juce::Colours::white, 0, 38, juce::Colour (0xff6d737c), 0, 82, false });
    g.setFont (juce::Font (juce::FontOptions (52.0f, juce::Font::bold | juce::Font::italic)));
    g.drawText ("KOBLACK", 0, 34, 1000, 50, juce::Justification::centred);
    g.setColour (look.red);
    g.setFont (juce::Font (juce::FontOptions (22.0f, juce::Font::bold | juce::Font::italic)));
    g.drawText ("PRODUCE - INFINITE EDITION", 0, 82, 1000, 26, juce::Justification::centred);
    g.setColour (look.chrome);
    g.setFont (juce::Font (juce::FontOptions (15.0f)));
    g.drawText (status, 24, 282, 952, 22, juce::Justification::centredLeft);
    if (auto s = proc.player.get()) {
        const int len = s->data.getNumSamples();
        g.setColour (look.red);
        for (int x = 0; x < 952; ++x) {
            const int a = (int) ((juce::int64) x * len / 952);
            const int n = juce::jmin (juce::jmax (1, len / 952), len - a);
            const float m = juce::jmin (1.0f, s->data.getMagnitude (0, a, n));
            g.drawVerticalLine (24 + x, 380 - m * 70, 381 + m * 70);
        }
    }
}
