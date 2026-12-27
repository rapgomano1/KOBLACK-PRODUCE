#pragma once
#include "PluginProcessor.h"
#include "UI/LookAndFeel.h"
class KoblackEditor : public juce::AudioProcessorEditor,
                      public juce::FileDragAndDropTarget, private juce::Timer {
public:
    explicit KoblackEditor (KoblackProcessor&);
    ~KoblackEditor() override { setLookAndFeel (nullptr); }
    void paint (juce::Graphics&) override;
    void resized() override;
    bool isInterestedInFileDrag (const juce::StringArray&) override { return true; }
    void filesDropped (const juce::StringArray& f, int, int) override { load (juce::File (f[0])); }
private:
    void timerCallback() override { repaint(); }
    void load (const juce::File&);
    static constexpr int N = 10;
    KoblackProcessor& proc;
    KoblackLook look;
    juce::Component content;
    juce::Slider knobs[N];
    juce::Label names[N];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> links[N];
    juce::TextButton open { "Cargar sample" }, play { "Play" }, stop { "Stop" }, loop { "Loop" };
    std::unique_ptr<juce::FileChooser> chooser;
    juce::String status { "Arrastra aqui un WAV, AIFF, FLAC u OGG" };
};
