#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
struct Sample { juce::AudioBuffer<float> data; double rate = 44100; };

// Monofonico. El audio usa try-lock y nunca libera memoria.
class SamplePlayer {
public:
    void set (std::shared_ptr<const Sample> s) {
        { const juce::SpinLock::ScopedLockType l (lock); sample.swap (s); restart = true; }
    }
    std::shared_ptr<const Sample> get() { const juce::SpinLock::ScopedLockType l (lock); return sample; }
    void prepare (double sr) { hostRate = sr; gain.reset (sr, 0.005); }
    void play (double semis = 0) { note = semis; restart = true; playing = true; }
    void stop() { playing = false; }
    std::atomic<bool> loop { false }, playing { false };
    void render (juce::AudioBuffer<float>& out, double semis) {
        const juce::SpinLock::ScopedTryLockType l (lock);
        if (! l.isLocked() || sample == nullptr) return;
        if (restart.exchange (false)) { pos = 0; gain.setCurrentAndTargetValue (0); }
        const auto& d = sample->data;
        const int len = d.getNumSamples();
        const double step = sample->rate / hostRate * std::pow (2.0, (semis + note) / 12.0);
        const double fade = sample->rate * 0.005;
        gain.setTargetValue (playing ? 1.0f : 0.0f);
        for (int i = 0; i < out.getNumSamples(); ++i) {
            const float g = gain.getNextValue();
            if (! playing && g <= 0.0f) return;
            if (pos >= len - 1) { if (loop) pos = 0; else { playing = false; return; } }
            const int p = (int) pos;
            const float frac = (float) (pos - p);
            const float edge = (float) juce::jlimit (0.0, 1.0, juce::jmin (pos, len - 1 - pos) / fade);
            for (int c = 0; c < out.getNumChannels(); ++c) {
                const float* r = d.getReadPointer (juce::jmin (c, d.getNumChannels() - 1));
                out.addSample (c, i, (r[p] + frac * (r[p + 1] - r[p])) * g * edge);
            }
            pos += step;
        }
    }
private:
    juce::SpinLock lock;
    std::shared_ptr<const Sample> sample;
    std::atomic<bool> restart { false };
    std::atomic<double> note { 0 };
    double pos = 0, hostRate = 44100;
    juce::SmoothedValue<float> gain;
};
