#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
struct KoblackLook : juce::LookAndFeel_V4 {
    const juce::Colour red { 0xffff1c2e }, chrome { 0xffd9dde3 };
    KoblackLook() {
        setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1a0307));
        setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffa00818));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    }
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos,
                           float a0, float a1, juce::Slider&) override {
        auto area = juce::Rectangle<int> (x, y, w, h).toFloat();
        const float d = juce::jmin (area.getWidth(), area.getHeight()) - 8.0f;
        auto k = area.withSizeKeepingCentre (d, d);
        const float angle = a0 + pos * (a1 - a0);
        juce::Path arc;
        arc.addCentredArc (k.getCentreX(), k.getCentreY(), d / 2, d / 2, 0, a0, angle, true);
        g.setColour (red.withAlpha (0.25f)); g.strokePath (arc, juce::PathStrokeType (8.0f));
        g.setColour (red); g.strokePath (arc, juce::PathStrokeType (3.0f));
        auto cap = k.reduced (d * 0.14f);
        g.setGradientFill ({ chrome, cap.getTopLeft(), juce::Colours::black, cap.getBottomRight(), false });
        g.fillEllipse (cap);
        g.setColour (juce::Colour (0xff0b0b0d)); g.fillEllipse (cap.reduced (d * 0.07f));
        juce::Path tick;
        tick.addRoundedRectangle (-1.5f, -cap.getWidth() / 2 + 3, 3.0f, d * 0.2f, 1.5f);
        g.setColour (juce::Colours::white);
        g.fillPath (tick, juce::AffineTransform::rotation (angle).translated (k.getCentreX(), k.getCentreY()));
    }
};
