cmake_minimum_required(VERSION 3.22)

project(VelvetComp VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(VELVET_BUILD_TESTS "Build the JUCE-free DSP unit tests" OFF)

if(VELVET_BUILD_TESTS)
    enable_testing()
    add_executable(velvet_tests tests/test_engine.cpp)
    target_include_directories(velvet_tests PRIVATE Source)
    add_test(NAME velvet_tests COMMAND velvet_tests)
endif()

option(VELVET_BUILD_PLUGIN "Build the audio plugin (requires network to fetch JUCE)" ON)

if(VELVET_BUILD_PLUGIN)
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.6
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)

    # AU is what Logic Pro loads; it can only be built on macOS.
    set(VELVET_FORMATS VST3 Standalone)
    if(APPLE)
        list(APPEND VELVET_FORMATS AU)
    endif()

    juce_add_plugin(VelvetComp
        PRODUCT_NAME                "Velvet Comp"
        COMPANY_NAME                "AJason"
        BUNDLE_ID                   com.ajason.velvetcomp
        PLUGIN_MANUFACTURER_CODE    Ajsn
        PLUGIN_CODE                 Vcmp
        FORMATS                     ${VELVET_FORMATS}
        IS_SYNTH                    FALSE
        NEEDS_MIDI_INPUT            FALSE
        NEEDS_MIDI_OUTPUT           FALSE
        AU_MAIN_TYPE                kAudioUnitType_Effect
        COPY_PLUGIN_AFTER_BUILD     TRUE
    )

    target_sources(VelvetComp PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
    )

    target_compile_definitions(VelvetComp PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
    )

    target_link_libraries(VelvetComp
        PRIVATE
            juce::juce_audio_utils
        PUBLIC
            juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags
    )
endif()
