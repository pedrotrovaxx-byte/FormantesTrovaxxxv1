#pragma once
#include <JuceHeader.h>
class PresetManager {
public:
    void initialise(juce::AudioProcessorValueTreeState&);
    void loadPreset(); void savePreset(); void showPresetMenu(); void loadByName(const juce::String&);
private:
    juce::AudioProcessorValueTreeState* apvts=nullptr; juce::File dir; std::vector<juce::String> names;
    void createFactory();
};