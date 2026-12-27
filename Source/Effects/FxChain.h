#pragma once
#include <juce_dsp/juce_dsp.h>
struct FxSettings { float drive, cutoff, chorus, phaser, delay, reverb, width, mix, master; };

class FxChain {
public:
    void prepare (const juce::dsp::ProcessSpec& s) {
        filter.prepare (s); chorus.prepare (s); phaser.prepare (s); reverb.prepare (s);
        mixer.prepare (s); out.prepare (s); out.setRampDurationSeconds (0.02);
        line.setMaximumDelayInSamples ((int) s.sampleRate);
        line.prepare (s);
        line.setDelay ((float) s.sampleRate * 0.375f);
        for (auto* v : { &drive, &echo, &width }) v->reset (s.sampleRate, 0.02);
    }
    void process (juce::AudioBuffer<float>& b, const FxSettings& p) {
        juce::dsp::AudioBlock<float> block (b);
        juce::dsp::ProcessContextReplacing<float> ctx (block);
        mixer.setWetMixProportion (p.mix);
        mixer.pushDrySamples (block);
        drive.setTargetValue (p.drive); echo.setTargetValue (p.delay); width.setTargetValue (p.width);
        filter.setCutoffFrequencyHz (p.cutoff);
        chorus.setMix (p.chorus); phaser.setMix (p.phaser);
        juce::dsp::Reverb::Parameters r;
        r.wetLevel = p.reverb * 0.5f; r.dryLevel = 1.0f - p.reverb * 0.5f;
        reverb.setParameters (r);
        for (int i = 0; i < b.getNumSamples(); ++i) {
            const float d = drive.getNextValue(), e = echo.getNextValue();
            for (int c = 0; c < b.getNumChannels(); ++c) {
                const float x = b.getSample (c, i);
                const float y = x + d * (std::tanh (x * 8.0f) * 0.6f - x);
                const float t = line.popSample (c);
                line.pushSample (c, y + t * 0.35f);
                b.setSample (c, i, y + t * e);
            }
        }
        filter.process (ctx); chorus.process (ctx); phaser.process (ctx); reverb.process (ctx);
        for (int i = 0; i < b.getNumSamples(); ++i) {
            const float w = width.getNextValue();
            const float l = b.getSample (0, i), rr = b.getSample (1, i);
            const float m = 0.5f * (l + rr), side = 0.5f * (l - rr) * w;
            b.setSample (0, i, m + side); b.setSample (1, i, m - side);
        }
        mixer.mixWetSamples (block);
        out.setGainDecibels (p.master);
        out.process (ctx);
    }
private:
    juce::dsp::LadderFilter<float> filter;
    juce::dsp::Chorus<float> chorus;
    juce::dsp::Phaser<float> phaser;
    juce::dsp::Reverb reverb;
    juce::dsp::DelayLine<float> line;
    juce::dsp::DryWetMixer<float> mixer;
    juce::dsp::Gain<float> out;
    juce::SmoothedValue<float> drive, echo, width;
};
