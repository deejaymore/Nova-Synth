#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

namespace NovaColours
{
    const juce::Colour bg       { 0xff12141a };
    const juce::Colour panel    { 0xff1b1e27 };
    const juce::Colour panelHi  { 0xff252935 };
    const juce::Colour accent   { 0xff27d3e0 };
    const juce::Colour accent2  { 0xffb46cff };
    const juce::Colour text     { 0xffdfe3ec };
    const juce::Colour textDim  { 0xff8a91a3 };
}

class NovaLookAndFeel : public juce::LookAndFeel_V4
{
public:
    NovaLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
};

// One knob / menu / switch bound to a parameter, with its caption.
class ParamControl : public juce::Component
{
public:
    ParamControl (juce::AudioProcessorValueTreeState& state, const juce::String& paramId, const juce::String& caption);
    void resized() override;

private:
    juce::Label label;
    std::unique_ptr<juce::Slider> slider;
    std::unique_ptr<juce::ComboBox> combo;
    std::unique_ptr<juce::ToggleButton> toggle;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sliderAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> comboAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> toggleAtt;
};

// Menu to pick the sample-layer instrument.
class SampleSelector : public juce::Component, private juce::Timer
{
public:
    explicit SampleSelector (NovaAudioProcessor& p);
    void resized() override;

private:
    void timerCallback() override;
    void refreshItems();

    NovaAudioProcessor& proc;
    juce::Label label;
    juce::ComboBox box;
    std::vector<SampleLibrary::Entry> entries;
};

struct SectionSpec
{
    juce::String title;
    std::vector<std::pair<juce::String, juce::String>> controls; // id ("#sample" = sample menu), caption
    int cellWidth = 84;
    int height = 118;
};

class Section : public juce::Component
{
public:
    Section (NovaAudioProcessor& p, const SectionSpec& spec);
    void paint (juce::Graphics&) override;
    void resized() override;
    int getPreferredHeight() const { return height; }

private:
    juce::String title;
    int cellWidth, height;
    juce::OwnedArray<juce::Component> controls;
};

class Page : public juce::Component
{
public:
    Page (NovaAudioProcessor& p, const std::vector<SectionSpec>& specs);
    void resized() override;

private:
    juce::OwnedArray<Section> sections;
};

class NovaAudioProcessorEditor : public juce::AudioProcessorEditor,
                                 private juce::ListBoxModel,
                                 private juce::Timer
{
public:
    explicit NovaAudioProcessorEditor (NovaAudioProcessor&);
    ~NovaAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // ListBoxModel
    int getNumRows() override;
    void paintListBoxItem (int row, juce::Graphics&, int width, int height, bool selected) override;
    void selectedRowsChanged (int lastRowSelected) override;

    void timerCallback() override;
    void refreshCategories();
    void rebuildFilter();
    void syncToProcessor();
    void stepPreset (int delta);
    void showSaveDialog();
    void confirmDelete();

    NovaAudioProcessor& proc;
    NovaLookAndFeel lnf;

    juce::Label presetName, presetCategory;
    juce::TextButton prevButton { "<" }, nextButton { ">" };
    juce::TextButton saveButton { "Guardar" }, deleteButton { "Borrar" };
    juce::ComboBox styleBox, categoryBox;
    juce::ListBox presetList { "Presets", this };
    juce::TabbedComponent tabs { juce::TabbedButtonBar::TabsAtTop };
    juce::MidiKeyboardComponent keyboard;
    std::unique_ptr<juce::AlertWindow> saveDialog;

    std::vector<int> filtered;     // preset indices shown in the list
    int shownPreset = -1;
    bool updatingList = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NovaAudioProcessorEditor)
};
