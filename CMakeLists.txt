
cmake_minimum_required(VERSION 3.22)

project(DirtyMoneyKeyFinder VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DirtyMoneyKeyFinder
    COMPANY_NAME "DirtyMoney"
    PLUGIN_MANUFACTURER_CODE Dmny
    PLUGIN_CODE DmKF
    FORMATS VST3
    PRODUCT_NAME "DirtyMoney KeyFinder"
    DESCRIPTION "Automatic Musical Key Detection"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)
juce_generate_juce_header(DirtyMoneyKeyFinder)
target_sources(DirtyMoneyKeyFinder
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(DirtyMoneyKeyFinder
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(DirtyMoneyKeyFinder
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
