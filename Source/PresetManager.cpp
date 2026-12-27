#include "PresetManager.h"
void PresetManager::initialise(juce::AudioProcessorValueTreeState& a){
    apvts=&a;
    dir=juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
        .getChildFile("TrovaEstudios").getChildFile("FormantesTrovaxxx").getChildFile("Presets");
    if(!dir.exists()) dir.createDirectory();
    createFactory();
}
void PresetManager::createFactory(){
    names={"01_Natural","02_ChoirBoy","03_DeepMale","04_HighFemale","05_Robot","06_Alien","07_Demon",
           "08_Angel","09_Radio","10_Telephone","11_Underwater","12_Space","13_Chipmunk","14_Giant",
           "15_Whisper","16_Shout","17_Vintage","18_Modern","19_Experimental","20_Custom"};
    for(auto& n:names){ auto f=dir.getChildFile(n+".xml"); if(!f.existsAsFile()){
        auto x=std::make_unique<juce::XmlElement>("PRESET"); x->setAttribute("name",n);
        x->setAttribute("FORMANT_SHIFT",0); x->setAttribute("MIX",10); x->setAttribute("SMOOTH",5);
        x->setAttribute("BASS",0); x->setAttribute("MED",0); x->setAttribute("HIGH",0); x->setAttribute("GAIN",0);
        x->writeTo(f); } }
}
void PresetManager::loadPreset(){
    juce::FileChooser c("Load Preset",dir,"*.xml");
    if(c.browseForFileToOpen()){ auto x=juce::XmlDocument::parse(c.getResult()); if(x) apvts->state=juce::ValueTree::fromXml(*x); }
}
void PresetManager::savePreset(){
    juce::FileChooser c("Save Preset",dir,"*.xml");
    if(c.browseForFileToSave(true)){ auto x=std::unique_ptr<juce::XmlElement>(apvts->copyState().createXml()); x->writeTo(c.getResult()); }
}
void PresetManager::showPresetMenu(){
    juce::PopupMenu m; int id=1; for(auto& n:names) m.addItem(id++,n,true,false);
    m.showMenuAsync(juce::PopupMenu::Options(),[this](int r){ if(r>0&&r<=(int)names.size()) loadByName(names[r-1]); });
}
void PresetManager::loadByName(const juce::String& n){
    auto f=dir.getChildFile(n+".xml"); auto x=juce::XmlDocument::parse(f); if(x) apvts->state=juce::ValueTree::fromXml(*x);
}