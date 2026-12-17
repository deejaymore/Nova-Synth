#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "SynthVoice.h"
#include "Presets.h"

static constexpr int numVoices = 16;

NovaAudioProcessor::NovaAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
    pp.init (apvts);

    synth.addSound (new SynthSound());
    for (int i = 0; i < numVoices; ++i)
        synth.addVoice (new SynthVoice (pp, library));

    rebuildPresetList();

    // Start on "Classic House Piano" if present, else the first synth lead.
    int start = 1;
    for (size_t i = 0; i < presetList.size(); ++i)
        if (presetList[i].name == "Classic House Piano") start = (int) i;
    setCurrentProgram (start);

    startTimer (5000);
}

void NovaAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate (sampleRate);
    for (int i = 0; i < synth.getNumVoices(); ++i)
        if (auto* v = dynamic_cast<SynthVoice*> (synth.getVoice (i)))
            v->prepare (sampleRate, samplesPerBlock);

    arp.prepare (sampleRate);
    fx.prepare (sampleRate, samplesPerBlock);
    keyboardState.reset();
}

bool NovaAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void NovaAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    buffer.clear();

    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);

    double bpm = 120.0, ppq = -1.0;
    if (auto* ph = getPlayHead())
    {
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm())
                bpm = *b;
            if (pos->getIsPlaying())
                if (auto p = pos->getPpqPosition())
                    ppq = *p;
        }
    }

    arp.process (midi, numSamples, bpm,
                 pp.arpOn->load() > 0.5f,
                 (int) pp.arpMode->load(),
                 (int) pp.arpRate->load(),
                 (int) pp.arpOct->load(),
                 pp.arpGate->load());

    synth.renderNextBlock (buffer, midi, 0, numSamples);
    fx.process (buffer, bpm, ppq, pp);
}

//============================================================================== Presets
juce::File NovaAudioProcessor::getUserPresetDir()
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
               .getChildFile ("Nova Synth").getChildFile ("Presets");
}

void NovaAudioProcessor::rebuildPresetList()
{
    presetList.clear();

    // Presets whose sample instrument isn't installed are hidden (e.g. the private vocal phrases).
    juce::StringArray installed;
    for (auto& s : library.getEntries())
        installed.add (s.id);

    const auto& factory = getFactoryPresets();
    for (int i = 0; i < (int) factory.size(); ++i)
    {
        if (factory[(size_t) i].sample.isNotEmpty() && ! installed.contains (factory[(size_t) i].sample))
            continue;
        PresetEntry e;
        e.name = factory[(size_t) i].name;
        e.category = factory[(size_t) i].category;
        e.style = factory[(size_t) i].style;
        e.sample = factory[(size_t) i].sample;
        e.factoryIndex = i;
        presetList.push_back (e);
    }

    auto files = getUserPresetDir().findChildFiles (juce::File::findFiles, false, "*.novapreset");
    files.sort();
    for (auto& f : files)
    {
        if (auto xml = juce::XmlDocument::parse (f))
        {
            PresetEntry e;
            e.isUser = true;
            e.file = f;
            e.name = xml->getStringAttribute ("name", f.getFileNameWithoutExtension());
            e.category = xml->getStringAttribute ("category", "User");
            e.style = xml->getStringAttribute ("style", "General");
            e.sample = xml->getStringAttribute ("sample");
            presetList.push_back (e);
        }
    }
}

void NovaAudioProcessor::rescanUserPresets()
{
    const juce::String currentName = juce::isPositiveAndBelow (currentPreset.load(), (int) presetList.size())
                                         ? presetList[(size_t) currentPreset.load()].name : juce::String();
    rebuildPresetList();
    for (size_t i = 0; i < presetList.size(); ++i)
        if (presetList[i].name == currentName) currentPreset = (int) i;
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

bool NovaAudioProcessor::saveUserPreset (const juce::String& name, const juce::String& category, const juce::String& style)
{
    const auto safeName = juce::File::createLegalFileName (name.trim());
    if (safeName.isEmpty())
        return false;

    auto dir = getUserPresetDir();
    dir.createDirectory();

    juce::XmlElement root ("NovaPreset");
    root.setAttribute ("name", name.trim());
    root.setAttribute ("category", category);
    root.setAttribute ("style", style);
    root.setAttribute ("sample", library.getCurrentId());
    if (auto state = apvts.copyState().createXml())
        root.addChildElement (state.release());

    if (! root.writeTo (dir.getChildFile (safeName + ".novapreset")))
        return false;

    rebuildPresetList();
    for (size_t i = 0; i < presetList.size(); ++i)
        if (presetList[i].isUser && presetList[i].name == name.trim())
            currentPreset = (int) i;
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
    return true;
}

bool NovaAudioProcessor::deleteUserPreset (int index)
{
    if (! juce::isPositiveAndBelow (index, (int) presetList.size()) || ! presetList[(size_t) index].isUser)
        return false;

    presetList[(size_t) index].file.deleteFile();
    rebuildPresetList();
    setCurrentProgram (0);
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
    return true;
}

int NovaAudioProcessor::getNumPrograms()
{
    return juce::jmax (1, (int) presetList.size());
}

const juce::String NovaAudioProcessor::getProgramName (int index)
{
    if (juce::isPositiveAndBelow (index, (int) presetList.size()))
        return presetList[(size_t) index].name;
    return {};
}

void NovaAudioProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, (int) presetList.size()))
        return;

    const auto& entry = presetList[(size_t) index];

    if (entry.isUser)
    {
        auto xml = juce::XmlDocument::parse (entry.file);
        if (xml == nullptr)
            return;
        if (auto* state = xml->getChildByName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*state));
    }
    else
    {
        for (auto* p : getParameters())
            if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
                rp->setValueNotifyingHost (rp->getDefaultValue());

        for (const auto& [id, value] : getFactoryPresets()[(size_t) entry.factoryIndex].values)
        {
            if (auto* rp = apvts.getParameter (id))
                rp->setValueNotifyingHost (rp->convertTo0to1 (value));
            else
                jassertfalse; // unknown parameter id in preset
        }
    }

    setSampleInstrument (entry.sample);
    currentPreset = index;
}

void NovaAudioProcessor::setSampleInstrument (const juce::String& id)
{
    library.select (id);
}

//============================================================================== State
void NovaAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    const int idx = currentPreset.load();
    state.setProperty ("preset", idx, nullptr);
    state.setProperty ("presetName", juce::isPositiveAndBelow (idx, (int) presetList.size())
                                         ? presetList[(size_t) idx].name : juce::String(), nullptr);
    state.setProperty ("sample", library.getCurrentId(), nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void NovaAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return;

    auto tree = juce::ValueTree::fromXml (*xml);
    const juce::String name = tree.getProperty ("presetName").toString();
    int idx = (int) tree.getProperty ("preset", 0);
    for (size_t i = 0; i < presetList.size(); ++i)
        if (presetList[i].name == name) idx = (int) i;

    apvts.replaceState (tree);
    setSampleInstrument (tree.getProperty ("sample").toString());
    currentPreset = idx;
}

juce::AudioProcessorEditor* NovaAudioProcessor::createEditor()
{
    return new NovaAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NovaAudioProcessor();
}
