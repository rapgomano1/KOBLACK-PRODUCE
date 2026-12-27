#include "PluginProcessor.h"
#include <iostream>
int main() {
    juce::ScopedJuceInitialiser_GUI init;
    int failed = 0;
    auto check = [&failed] (bool ok, const char* what) { std::cout << (ok ? "OK    " : "FALLO ") << what << "\n"; failed += ! ok; };
    KoblackProcessor p;
    p.prepareToPlay (48000, 512);
    auto s = std::make_shared<Sample>();
    s->rate = 48000; s->data.setSize (1, 48000);
    for (int i = 0; i < 48000; ++i) s->data.setSample (0, i, 0.5f * std::sin (i * 0.05f));
    p.player.set (s);
    for (auto* id : { "drive", "chorus", "phaser", "delay", "reverb" })
        p.params.getParameter (id)->setValueNotifyingHost (0.7f);
    juce::AudioBuffer<float> b (2, 512);
    juce::MidiBuffer midi;
    midi.addEvent (juce::MidiMessage::noteOn (1, 60, 1.0f), 0);
    float peak = 0; bool finite = true;
    for (int k = 0; k < 50; ++k) {
        p.processBlock (b, midi); midi.clear();
        peak = juce::jmax (peak, b.getMagnitude (0, 512));
        for (int i = 0; i < 512; ++i) finite &= std::isfinite (b.getSample (0, i));
    }
    check (peak > 0.01f, "MIDI dispara el sample y hay audio");
    check (finite && peak < 4.0f, "salida estable con efectos");
    juce::MemoryBlock state;
    auto* pitch = p.params.getParameter ("pitch");
    pitch->setValueNotifyingHost (0.75f);
    p.getStateInformation (state);
    pitch->setValueNotifyingHost (0.0f);
    p.setStateInformation (state.getData(), (int) state.getSize());
    check (std::abs (pitch->getValue() - 0.75f) < 0.001f, "el estado se recupera");
    return failed;
}
