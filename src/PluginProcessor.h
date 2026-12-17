#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "Params.h"
#include "Arpeggiator.h"
#include "FxChain.h"
#include "SampleLibrary.h"

struct PresetEntry
{
    juce::String name, category, style, sample;
    bool isUser = false;
    int factoryIndex = -1;
    juce::File file;
};

class NovaAudioProcessor : public juce::AudioProcessor,
                           private juce::Timer
{
public:
    NovaAudioProcessor();
    ~NovaAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentPreset.load(); }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Presets (message thread)
    const std::vector<PresetEntry>& getPresetList() const { return presetList; }
    static juce::File getUserPresetDir();
    void rescanUserPresets();
    bool saveUserPreset (const juce::String& name, const juce::String& category, const juce::String& style);
    bool deleteUserPreset (int index);

    // Sample layer instrument (message thread)
    void setSampleInstrument (const juce::String& id);
    juce::String getSampleInstrument() const { return library.getCurrentId(); }
    SampleLibrary& getLibrary() { return library; }

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

private:
    void timerCallback() override { library.collectGarbage(); }
    void rebuildPresetList();

    ParamPointers pp;
    SampleLibrary library;
    juce::Synthesiser synth;
    Arpeggiator arp;
    FxChain fx;
    std::atomic<int> currentPreset { 0 };
    std::vector<PresetEntry> presetList;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NovaAudioProcessor)
};
