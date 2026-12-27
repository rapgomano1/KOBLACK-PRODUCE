#include "PluginEditor.h"
static juce::AudioProcessorValueTreeState::ParameterLayout layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    auto add = [&l] (const char* id, const char* name, float lo, float hi, float def, float skew = 1.0f) {
        l.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { id, 1 }, name,
               juce::NormalisableRange<float> (lo, hi, 0.0f, skew), def)); };
    add ("pitch", "Pitch", -24, 24, 0);
    add ("filter", "Filter", 40, 20000, 20000, 0.3f);
    add ("drive", "Distortion", 0, 1, 0);
    add ("chorus", "Chorus", 0, 1, 0);
    add ("phaser", "Phaser", 0, 1, 0);
    add ("delay", "Delay", 0, 1, 0);
    add ("reverb", "Reverb", 0, 1, 0);
    add ("width", "Width", 0, 2, 1);
    add ("mix", "Mix", 0, 1, 1);
    add ("master", "Master", -60, 6, -6);
    return l;
}
KoblackProcessor::KoblackProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      params (*this, nullptr, "KOBLACK", layout()) {}
void KoblackProcessor::prepareToPlay (double sr, int block) {
    player.prepare (sr);
    fx.prepare ({ sr, (juce::uint32) block, 2 });
}
void KoblackProcessor::processBlock (juce::AudioBuffer<float>& b, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    b.clear();
    // MIDI al inicio del bloque; nota 60 = tono original.
    for (const auto m : midi) {
        const auto msg = m.getMessage();
        if (msg.isNoteOn()) player.play (msg.getNoteNumber() - 60);
        else if (msg.isNoteOff()) player.stop();
    }
    auto v = [this] (const char* id) { return params.getRawParameterValue (id)->load(); };
    player.render (b, v ("pitch"));
    fx.process (b, { v ("drive"), v ("filter"), v ("chorus"), v ("phaser"), v ("delay"),
                     v ("reverb"), v ("width"), v ("mix"), v ("master") });
}
bool KoblackProcessor::loadSample (const juce::File& file) {
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> r (formats.createReaderFor (file));
    if (r == nullptr || r->lengthInSamples < 2 || r->lengthInSamples > r->sampleRate * 600) return false;
    auto s = std::make_shared<Sample>();
    s->rate = r->sampleRate;
    s->data.setSize ((int) juce::jmin (2u, r->numChannels), (int) r->lengthInSamples);
    if (! r->read (&s->data, 0, (int) r->lengthInSamples, 0, true, true)) return false;
    player.stop();
    player.set (std::move (s));
    params.state.setProperty ("sample", file.getFullPathName(), nullptr);
    return true;
}
void KoblackProcessor::getStateInformation (juce::MemoryBlock& dest) {
    auto state = params.copyState();
    state.setProperty ("loop", player.loop.load(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, dest);
}
void KoblackProcessor::setStateInformation (const void* data, int size) {
    auto xml = getXmlFromBinary (data, size);
    if (xml == nullptr || ! xml->hasTagName (params.state.getType())) return;
    params.replaceState (juce::ValueTree::fromXml (*xml));
    player.loop = (bool) params.state.getProperty ("loop", false);
    player.stop();
    player.set (nullptr);
    const auto path = params.state.getProperty ("sample").toString();
    if (juce::File::isAbsolutePath (path)) loadSample (juce::File (path));
}
juce::AudioProcessorEditor* KoblackProcessor::createEditor() { return new KoblackEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new KoblackProcessor(); }
