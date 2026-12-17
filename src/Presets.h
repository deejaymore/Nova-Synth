#pragma once

#include <juce_core/juce_core.h>
#include <vector>
#include <utility>

// A factory preset: values are in real units (Hz, seconds, choice index, 0/1 for switches).
// Any parameter not listed is reset to its default.
struct FactoryPreset
{
    juce::String name;
    juce::String category;
    juce::String style;   // General, House, Tech House, Dance
    juce::String sample;  // sample instrument id ("Category/Name"), empty = none
    std::vector<std::pair<juce::String, float>> values;
};

const std::vector<FactoryPreset>& getFactoryPresets();
juce::StringArray getPresetCategories();
juce::StringArray getPresetStyles();
