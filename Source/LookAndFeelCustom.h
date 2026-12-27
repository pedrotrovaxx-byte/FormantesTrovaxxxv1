#pragma once
#include <JuceHeader.h>
class LookAndFeelCustom : public juce::LookAndFeel_V4 {
public:
    LookAndFeelCustom(){
        setColour(juce::Slider::thumbColourId,juce::Colour(0xFFE8B84A));
        setColour(juce::Slider::trackColourId,juce::Colour(0xFF3A3A3A));
        setColour(juce::Slider::backgroundColourId,juce::Colour(0xFF1A1A1A));
        setColour(juce::TextButton::buttonColourId,juce::Colour(0xFF2A2A2A));
        setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xFFFF8C00));
        setColour(juce::TextButton::textColourOffId,juce::Colour(0xFFE8B84A));
        setColour(juce::Label::textColourId,juce::Colour(0xFFE8B84A));
    }
};