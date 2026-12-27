#pragma once
#include <JuceHeader.h>
class FormantShifter {
public:
    FormantShifter();
    ~FormantShifter();
    void prepareToPlay(double, int);
    void processBlock(juce::AudioBuffer<float>&, juce::AudioPlayHead::CurrentPositionInfo&);
    void setFormantShift(float); void setMix(float); void setSmooth(float);
    void setBypass(bool); void setLiveMode(bool); void reset();
private:
    juce::dsp::FFT fft; int fftSize=2048, hopSize=512, idx=0; double sr=44100;
    juce::HeapBlock<float> win, inL, inR, outL, outR, mag, phs;
    std::atomic<float> fShift{0}, mix{1}, sm{0.5};
    std::atomic<bool> bypass{false}, live{false};
    float curShift=0, curMix=1, curSm=0.5;
    float smooth(float c, float t, float s);
    void shift(juce::HeapBlock<float>&, juce::HeapBlock<float>&, float);
};