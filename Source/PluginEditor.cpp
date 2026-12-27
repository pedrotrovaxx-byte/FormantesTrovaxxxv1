#include "PluginEditor.h"
FormantesTrovaxxxAudioProcessorEditor::FormantesTrovaxxxAudioProcessorEditor(FormantesTrovaxxxAudioProcessor& p)
    : AudioProcessorEditor(&p), ap(p) {
    setSize(1100,620); setResizable(true,true); setResizeLimits(900,500,1400,800);
    title.setText("FORMANTES TROVAXXX",juce::dontSendNotification); title.setFont(juce::Font(46.0f,juce::Font::bold));
    title.setColour(juce::Label::textColourId,juce::Colour(0xFFE8B84A)); addAndMakeVisible(title);
    ver.setText("VERSION 1.0",juce::dontSendNotification); ver.setColour(juce::Label::textColourId,juce::Colour(0xFFFF6B00)); addAndMakeVisible(ver);
    sub.setText("TROVAESTUDIOS VST3",juce::dontSendNotification); sub.setColour(juce::Label::textColourId,juce::Colour(0xFFFF8C00)); addAndMakeVisible(sub);
    load.setButtonText("LOAD"); save.setButtonText("SAVE"); preset.setButtonText("PRESETS");
    addAndMakeVisible(load); addAndMakeVisible(save); addAndMakeVisible(preset);
    load.onClick=[this]{ ap.getPresets().loadPreset(); }; save.onClick=[this]{ ap.getPresets().savePreset(); };
    preset.onClick=[this]{ ap.getPresets().showPresetMenu(); };
    mix.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); mix.setRange(0,10,0.1); mixL.setText("MIX",juce::dontSendNotification);
    smooth.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); smooth.setRange(0,10,0.1); smL.setText("SMOOTH",juce::dontSendNotification);
    on.setButtonText("ON"); on.setClickingTogglesState(true); on.setToggleState(true,juce::dontSendNotification);
    bypass.setButtonText("BYPASS"); bypass.setClickingTogglesState(true);
    live.setButtonText("LIVE"); live.setClickingTogglesState(true);
    addAndMakeVisible(mix); addAndMakeVisible(mixL); addAndMakeVisible(smooth); addAndMakeVisible(smL);
    addAndMakeVisible(on); addAndMakeVisible(bypass); addAndMakeVisible(live);
    mixA=std::make_unique<A::SliderAttachment>(ap.apvts,"MIX",mix);
    smA=std::make_unique<A::SliderAttachment>(ap.apvts,"SMOOTH",smooth);
    byA=std::make_unique<A::ButtonAttachment>(ap.apvts,"BYPASS",bypass);
    lA=std::make_unique<A::ButtonAttachment>(ap.apvts,"LIVE",live);
    formant.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); formant.setRange(-24,24,0.1);
    formant.setTextBoxStyle(juce::Slider::NoTextBox,true,0,0);
    fsL.setText("FORMANT SHIFT",juce::dontSendNotification); fsL.setFont(juce::Font(20.0f,juce::Font::bold));
    val.setText("0.0",juce::dontSendNotification); val.setFont(juce::Font(24.0f,juce::Font::monospaced));
    val.setColour(juce::Label::backgroundColourId,juce::Colour(0xFFFFD700)); val.setColour(juce::Label::textColourId,juce::Colours::black);
    minus.setButtonText("-"); plus.setButtonText("+");
    addAndMakeVisible(formant); addAndMakeVisible(fsL); addAndMakeVisible(val); addAndMakeVisible(minus); addAndMakeVisible(plus);
    fsA=std::make_unique<A::SliderAttachment>(ap.apvts,"FORMANT_SHIFT",formant);
    minus.onClick=[this]{ formant.setValue(juce::jlimit(-24.0f,24.0f,formant.getValue()-0.1f)); };
    plus.onClick =[this]{ formant.setValue(juce::jlimit(-24.0f,24.0f,formant.getValue()+0.1f)); };
    formant.onValueChange=[this]{ val.setText(juce::String::formatted("%.1f",formant.getValue()),juce::dontSendNotification); };
    auto setup=[&](juce::Slider& s,juce::Label& l,const juce::String& n){ s.setSliderStyle(juce::Slider::LinearVertical); s.setRange(-2,3,0.1); l.setText(n,juce::dontSendNotification); addAndMakeVisible(s); addAndMakeVisible(l); };
    setup(bass,bL,"BASS"); setup(med,mL,"MED"); setup(high,hL,"HIGH"); setup(gain,gL,"GAIN");
    bA=std::make_unique<A::SliderAttachment>(ap.apvts,"BASS",bass);
    mA=std::make_unique<A::SliderAttachment>(ap.apvts,"MED",med);
    hA=std::make_unique<A::SliderAttachment>(ap.apvts,"HIGH",high);
    gA=std::make_unique<A::SliderAttachment>(ap.apvts,"GAIN",gain);
    oL.setText("OUT",juce::dontSendNotification); addAndMakeVisible(oL);
    startTimerHz(30); resized();
}
FormantesTrovaxxxAudioProcessorEditor::~FormantesTrovaxxxAudioProcessorEditor()=default;
void FormantesTrovaxxxAudioProcessorEditor::paint(juce::Graphics& g){
    g.fillAll(juce::Colour(0xFF1A1A1A)); g.setColour(juce::Colour(0xFFD4A017)); g.drawRect(getLocalBounds().toFloat(),3.0f);
    auto scr=[&](float x,float y){ g.setColour(juce::Colour(0xFF888888)); g.fillEllipse(x-12,y-12,24,24); g.setColour(juce::Colour(0xFFCCCCCC)); g.fillEllipse(x-10,y-10,20,20); g.setColour(juce::Colour(0xFF444444)); g.fillRect(x-8,y-1,16,2); g.fillRect(x-1,y-8,2,16); };
    scr(25,25); scr(getWidth()-25,25); scr(25,getHeight()-25); scr(getWidth()-25,getHeight()-25);
}
void FormantesTrovaxxxAudioProcessorEditor::resized(){
    auto a=getLocalBounds().reduced(20); auto top=a.removeFromTop(90);
    title.setBounds(top.removeFromLeft(600)); ver.setBounds(top.removeFromLeft(150)); top.removeFromLeft(50);
    preset.setBounds(top.removeFromRight(100)); save.setBounds(top.removeFromRight(90)); load.setBounds(top.removeFromRight(90));
    sub.setBounds(a.removeFromTop(30).reduced(200,0));
    auto main=a; auto left=main.removeFromLeft(280); auto right=main.removeFromRight(380); auto ctr=main;
    mixL.setBounds(left.removeFromTop(25)); mix.setBounds(left.removeFromTop(180).reduced(30,10)); on.setBounds(left.removeFromTop(40).reduced(60,5));
    left.removeFromTop(20); smL.setBounds(left.removeFromTop(25)); smooth.setBounds(left.removeFromTop(180).reduced(30,10));
    bypass.setBounds(left.removeFromTop(35).reduced(40,5)); live.setBounds(left.removeFromTop(50).reduced(20,5));
    fsL.setBounds(ctr.removeFromBottom(40)); formant.setBounds(ctr.reduced(40));
    val.setBounds(ctr.removeFromBottom(40).withWidth(120).withX(ctr.getX()+ctr.getWidth()/2-60));
    minus.setBounds(val.getBounds().translated(-50,0).withWidth(40)); plus.setBounds(val.getBounds().translated(130,0).withWidth(40));
    auto eq=right; bL.setBounds(eq.removeFromTop(25)); auto fa=eq.removeFromTop(320); int fw=fa.getWidth()/4;
    bass.setBounds(fa.removeFromLeft(fw).reduced(5,0)); med.setBounds(fa.removeFromLeft(fw).reduced(5,0));
    high.setBounds(fa.removeFromLeft(fw).reduced(5,0)); gain.setBounds(fa.removeFromLeft(fw).reduced(5,0));
    mL.setBounds(bL.getBounds().translated(fw,0)); hL.setBounds(bL.getBounds().translated(fw*2,0)); gL.setBounds(bL.getBounds().translated(fw*3,0));
    oL.setBounds(eq.removeFromTop(25));
}
void FormantesTrovaxxxAudioProcessorEditor::timerCallback(){ repaint(); }