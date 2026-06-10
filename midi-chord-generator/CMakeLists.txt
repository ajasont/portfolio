cmake_minimum_required(VERSION 3.22)

project(Chordsmith VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS version")

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.8
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# AU is the format Logic Pro loads; it is ignored automatically on
# non-Apple platforms, where the Standalone target is used for development.
juce_add_plugin(Chordsmith
    COMPANY_NAME "AJT Audio"
    BUNDLE_ID com.ajtaudio.chordsmith
    PLUGIN_MANUFACTURER_CODE AjTa
    PLUGIN_CODE Chsm
    FORMATS AU Standalone
    PRODUCT_NAME "Chordsmith"
    IS_SYNTH FALSE
    IS_MIDI_EFFECT TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    AU_MAIN_TYPE kAudioUnitType_MIDIProcessor
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(Chordsmith)

target_sources(Chordsmith
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(Chordsmith
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(Chordsmith
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
