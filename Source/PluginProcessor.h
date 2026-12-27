#pragma once
#include <JuceHeader.h>
#include "FormantShifter.h"
#include "PresetManager.h"
class FormantesTrovaxxxAudioProcessor : public juce::AudioProcessor {
public:
    FormantesTrovaxxxAudioProcessor();
    ~FormantesTrovaxxxAudioProcessor() override;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Formantes Trovaxxx"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts{ *this, nullptr, "Parameters", createParameterLayout() };
    FormantShifter& getShifter() { return shifter; }
    PresetManager&  getPresets() { return presets; }
    float getLevelL() const { return levelL; }
    float getLevelR() const { return levelR; }
private:
    FormantShifter shifter;
    PresetManager  presets;
    juce::dsp::Gain<float> gainStage;
    float levelL = 0, levelR = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FormantesTrovaxxxAudioProcessor)
};