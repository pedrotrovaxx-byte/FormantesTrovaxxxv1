cmake_minimum_required(VERSION 3.15)
project(FormantesTrovaxxx VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_plugin(FormantesTrovaxxx
    COMPANY_NAME "TrovaEstudios"
    PLUGIN_MANUFACTURER_CODE Trvx
    PLUGIN_CODE Frmx
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "Formantes Trovaxxx"
    VERSION "1.0.0")

target_sources(FormantesTrovaxxx PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/FormantShifter.cpp
    Source/PresetManager.cpp)

juce_generate_juce_header(FormantesTrovaxxx)

target_include_directories(FormantesTrovaxxx PRIVATE
    ${CMAKE_SOURCE_DIR}/JUCE/modules)

target_compile_definitions(FormantesTrovaxxx PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0)

target_link_libraries(FormantesTrovaxxx PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags)
