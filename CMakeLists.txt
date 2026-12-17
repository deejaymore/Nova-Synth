cmake_minimum_required(VERSION 3.22)
project(NovaSynth VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE 8: a local copy (libs/JUCE or -DJUCE_DIR=path), otherwise it is downloaded (git) the first time.
if(NOT JUCE_DIR AND EXISTS ${CMAKE_SOURCE_DIR}/libs/JUCE/CMakeLists.txt)
    set(JUCE_DIR ${CMAKE_SOURCE_DIR}/libs/JUCE)
endif()
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.9 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(NovaSynth
    COMPANY_NAME "Deejaymore"
    BUNDLE_ID com.deejaymore.novasynth
    PLUGIN_MANUFACTURER_CODE Nova
    PLUGIN_CODE Nvs1
    FORMATS VST3 Standalone
    PRODUCT_NAME "Nova Synth"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Instrument Synth)

target_sources(NovaSynth PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/Params.cpp
    src/Presets.cpp)

target_compile_definitions(NovaSynth PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(NovaSynth
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Private tool (not in the repository): imports the author's own licensed libraries for personal use.
if(EXISTS ${CMAKE_SOURCE_DIR}/tools/Importer.cpp)
    juce_add_console_app(NovaImporter PRODUCT_NAME "NovaImporter")
    target_sources(NovaImporter PRIVATE tools/Importer.cpp)
    target_compile_definitions(NovaImporter PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
    target_link_libraries(NovaImporter
        PRIVATE juce::juce_audio_formats
        PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()

# Tool that builds the FREE factory samples (Salamander pianos + synthesised keys, organs, voices).
juce_add_console_app(NovaForge PRODUCT_NAME "NovaForge")
target_sources(NovaForge PRIVATE tools/Forge.cpp)
target_compile_definitions(NovaForge PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_USE_FLAC=1)
target_link_libraries(NovaForge
    PRIVATE juce::juce_audio_formats
    PUBLIC juce::juce_recommended_config_flags)

# Offline test: renders every preset and reports level / pitch.
juce_add_console_app(NovaRenderTest PRODUCT_NAME "NovaRenderTest")
target_sources(NovaRenderTest PRIVATE
    tools/RenderTest.cpp
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/Params.cpp
    src/Presets.cpp)
target_compile_definitions(NovaRenderTest PRIVATE
    JucePlugin_Name="Nova Synth" JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(NovaRenderTest
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags)
