#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class FormantesTrovaxxxAudioProcessorEditor : public juce::AudioProcessorEditor, public juce::Timer {
public:
    explicit FormantesTrovaxxxAudioProcessorEditor(FormantesTrovaxxxAudioProcessor&);
    ~FormantesTrovaxxxAudioProcessorEditor() override;
    void paint(juce::Graphics&) override; void resized() override; void timerCallback() override;
private:
    FormantesTrovaxxxAudioProcessor& ap;
    juce::Label title, ver, sub, mixL, smL, fsL, val, bL, mL, hL, gL, oL;
    juce::TextButton load,save,preset,on,bypass,live,minus,plus;
    juce::Slider mix,smooth,formant,bass,med,high,gain;
    using A=juce::AudioProcessorValueTreeState;
    std::unique_ptr<A::SliderAttachment> mixA,smA,fsA,bA,mA,hA,gA;
    std::unique_ptr<A::ButtonAttachment> byA,lA;
};