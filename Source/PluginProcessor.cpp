#include "PluginProcessor.h"
#include "PluginEditor.h"

FormantesTrovaxxxAudioProcessor::FormantesTrovaxxxAudioProcessor()
    : AudioProcessor(juce::AudioProcessor::BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)) {
    presets.initialise(apvts);
}

FormantesTrovaxxxAudioProcessor::~FormantesTrovaxxxAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout
FormantesTrovaxxxAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterFloat>("FORMANT_SHIFT","Formant Shift",juce::NormalisableRange<float>(-24,24,0.1f),0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("MIX","Mix",juce::NormalisableRange<float>(0,10,0.1f),10));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("SMOOTH","Smooth",juce::NormalisableRange<float>(0,10,0.1f),5));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("BASS","Bass",juce::NormalisableRange<float>(-2,3,0.1f),0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("MED","Mid",juce::NormalisableRange<float>(-2,3,0.1f),0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("HIGH","High",juce::NormalisableRange<float>(-2,3,0.1f),0));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("GAIN","Gain",juce::NormalisableRange<float>(-12,12,0.1f),0));
    p.push_back(std::make_unique<juce::AudioParameterBool>("BYPASS","Bypass",false));
    p.push_back(std::make_unique<juce::AudioParameterBool>("LIVE","Live",false));
    return { p.begin(), p.end() };
}

void FormantesTrovaxxxAudioProcessor::prepareToPlay(double sr, int blk) {
    shifter.prepareToPlay(sr, blk);
    juce::dsp::ProcessSpec spec{ sr, static_cast<juce::uint32>(blk), 2 };
    gainStage.prepare(spec);
}

void FormantesTrovaxxxAudioProcessor::releaseResources() {}

void FormantesTrovaxxxAudioProcessor::processBlock(juce::AudioBuffer<float>& buf, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    shifter.setFormantShift(*apvts.getRawParameterValue("FORMANT_SHIFT"));
    shifter.setMix(*apvts.getRawParameterValue("MIX"));
    shifter.setSmooth(*apvts.getRawParameterValue("SMOOTH"));
    shifter.setBypass(*apvts.getRawParameterValue("BYPASS"));
    shifter.setLiveMode(*apvts.getRawParameterValue("LIVE"));
    juce::AudioPlayHead::CurrentPositionInfo pos;
    shifter.processBlock(buf, pos);
    gainStage.setGainDecibels(*apvts.getRawParameterValue("GAIN"));
    juce::dsp::AudioBlock<float> block(buf);
    gainStage.process(juce::dsp::ProcessContextReplacing<float>(block));
    levelL = buf.getRMSLevel(0,0,buf.getNumSamples());
    levelR = buf.getNumChannels()>1 ? buf.getRMSLevel(1,0,buf.getNumSamples()) : levelL;
}

juce::AudioProcessorEditor* FormantesTrovaxxxAudioProcessor::createEditor() { return new FormantesTrovaxxxAudioProcessorEditor(*this); }

void FormantesTrovaxxxAudioProcessor::getStateInformation(juce::MemoryBlock& d) {
    auto x = std::unique_ptr<juce::XmlElement>(apvts.copyState().createXml());
    copyXmlToBinary(*x, d);
}

void FormantesTrovaxxxAudioProcessor::setStateInformation(const void* d, int s) {
    auto x = std::unique_ptr<juce::XmlElement>(getXmlFromBinary(d,s));
    if (x && x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FormantesTrovaxxxAudioProcessor(); }
