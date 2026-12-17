#pragma once

#include <juce_audio_formats/juce_audio_formats.h>
#include <map>

// One loaded sample instrument (several key zones).
struct SampleSet : public juce::ReferenceCountedObject
{
    using Ptr = juce::ReferenceCountedObjectPtr<SampleSet>;

    struct Zone
    {
        juce::AudioBuffer<float> audio; // always stereo
        double sampleRate = 44100.0;
        int root = 60, lo = 0, hi = 127;
        bool pitched = true;
    };

    juce::String id;
    std::vector<Zone> zones;

    const Zone* findZone (int note) const
    {
        const Zone* best = nullptr;
        int bestDist = 1 << 20;
        for (auto& z : zones)
        {
            if (note >= z.lo && note <= z.hi)
                return &z;
            const int d = std::abs (note - z.root);
            if (z.pitched && d < bestDist) { bestDist = d; best = &z; }
        }
        return best; // for kits (unpitched), keys without a zone are silent
    }
};

// Scans <Documents>/Nova Synth/Samples/<Category>/<Instrument>/ and loads instruments on demand.
// Loading happens on the message thread; the audio thread only reads getCurrent().
class SampleLibrary
{
public:
    struct Entry { juce::String category, name, id; juce::File dir; };

    SampleLibrary()
    {
        formats.registerBasicFormats();
        rescan();
    }

    static juce::File getRoot()
    {
        return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                   .getChildFile ("Nova Synth").getChildFile ("Samples");
    }

    void rescan()
    {
        const juce::ScopedLock sl (lock);
        entries.clear();
        for (auto& catDir : getRoot().findChildFiles (juce::File::findDirectories, false))
        {
            auto instruments = catDir.findChildFiles (juce::File::findDirectories, false);
            instruments.sort();
            for (auto& inst : instruments)
                entries.push_back ({ catDir.getFileName(), inst.getFileName(),
                                     catDir.getFileName() + "/" + inst.getFileName(), inst });
        }
        std::sort (entries.begin(), entries.end(), [] (const Entry& a, const Entry& b)
                   { return a.category == b.category ? a.name < b.name : a.category < b.category; });
    }

    std::vector<Entry> getEntries() const
    {
        const juce::ScopedLock sl (lock);
        return entries;
    }

    // Selects an instrument by id ("Category/Name"); empty id = none. Returns false if not found.
    bool select (const juce::String& id)
    {
        const juce::ScopedLock sl (lock);
        currentId = id;

        if (id.isEmpty())
        {
            current.store (nullptr);
            return true;
        }

        SampleSet::Ptr set;
        auto it = cache.find (id);
        if (it != cache.end())
            set = it->second;
        else
        {
            set = load (id);
            if (set != nullptr)
                cache[id] = set;
        }

        current.store (set.get());
        lastUsed[id] = juce::Time::getMillisecondCounter();
        return set != nullptr;
    }

    juce::String getCurrentId() const
    {
        const juce::ScopedLock sl (lock);
        return currentId;
    }

    // Audio thread: the returned object stays alive while it is current and for a while after.
    SampleSet* getCurrent() const noexcept { return current.load(); }

    // Message thread: frees instruments that are no longer selected nor playing.
    void collectGarbage()
    {
        const juce::ScopedLock sl (lock);
        const auto now = juce::Time::getMillisecondCounter();
        for (auto it = cache.begin(); it != cache.end();)
        {
            const bool isCurrent = it->second.get() == current.load();
            const bool stale = now - lastUsed[it->first] > 30000;
            if (! isCurrent && stale && it->second->getReferenceCount() == 1)
                it = cache.erase (it);
            else
            {
                if (isCurrent) lastUsed[it->first] = now;
                ++it;
            }
        }
    }

private:
    SampleSet::Ptr load (const juce::String& id)
    {
        juce::File dir;
        for (auto& e : entries)
            if (e.id == id) dir = e.dir;
        if (! dir.isDirectory())
            return nullptr;

        SampleSet::Ptr set (new SampleSet());
        set->id = id;

        auto zonesFile = dir.getChildFile ("zones.txt");
        if (zonesFile.existsAsFile())
        {
            juce::StringArray lines;
            zonesFile.readLines (lines);
            for (auto& line : lines)
            {
                auto t = juce::StringArray::fromTokens (line, "|", "");
                if (t.size() < 5) continue;
                SampleSet::Zone z;
                if (! readAudio (dir.getChildFile (t[0]), z)) continue;
                z.root = t[1].getIntValue(); z.lo = t[2].getIntValue(); z.hi = t[3].getIntValue();
                z.pitched = t[4].getIntValue() != 0;
                set->zones.push_back (std::move (z));
            }
        }
        else
        {
            // A plain folder of WAVs: each file's note comes from its name (e.g. "C3", "060"), else C3.
            auto files = dir.findChildFiles (juce::File::findFiles, false, "*.wav;*.aif;*.aiff;*.flac");
            for (auto& f : files)
            {
                SampleSet::Zone z;
                if (! readAudio (f, z)) continue;
                z.root = noteFromName (f.getFileNameWithoutExtension());
                set->zones.push_back (std::move (z));
            }
            std::sort (set->zones.begin(), set->zones.end(), [] (auto& a, auto& b) { return a.root < b.root; });
            for (size_t i = 0; i < set->zones.size(); ++i)
            {
                auto& z = set->zones[i];
                z.lo = i == 0 ? 0 : (set->zones[i - 1].root + z.root) / 2 + 1;
                z.hi = i + 1 == set->zones.size() ? 127 : (z.root + set->zones[i + 1].root) / 2;
            }
        }

        return set->zones.empty() ? nullptr : set;
    }

    bool readAudio (const juce::File& f, SampleSet::Zone& z)
    {
        std::unique_ptr<juce::AudioFormatReader> r (formats.createReaderFor (f));
        if (r == nullptr) return false;
        const int len = (int) juce::jmin<juce::int64> (r->lengthInSamples, (juce::int64) (r->sampleRate * 12.0));
        juce::AudioBuffer<float> tmp ((int) juce::jmax (1u, r->numChannels), len);
        r->read (&tmp, 0, len, 0, true, true);
        z.audio.setSize (2, len + 2);
        z.audio.clear();
        z.audio.copyFrom (0, 0, tmp, 0, 0, len);
        z.audio.copyFrom (1, 0, tmp, tmp.getNumChannels() > 1 ? 1 : 0, 0, len);
        z.sampleRate = r->sampleRate;
        return true;
    }

    static int noteFromName (const juce::String& name)
    {
        // 3-digit MIDI number
        for (int i = 0; i + 3 <= name.length(); ++i)
        {
            auto s = name.substring (i, i + 3);
            if (s.containsOnly ("0123456789") && (i == 0 || ! juce::CharacterFunctions::isDigit (name[i - 1]))
                && (i + 3 == name.length() || ! juce::CharacterFunctions::isDigit (name[i + 3])))
                return juce::jlimit (0, 127, s.getIntValue());
        }
        // Note name, Ableton convention (C3 = 60)
        static const int pcs[] = { 9, 11, 0, 2, 4, 5, 7 };
        for (int i = 0; i < name.length(); ++i)
        {
            const auto c = juce::CharacterFunctions::toUpperCase (name[i]);
            if (c < 'A' || c > 'G') continue;
            if (i > 0 && juce::CharacterFunctions::isLetter (name[i - 1])) continue;
            int j = i + 1, pc = pcs[c - 'A'];
            if (j < name.length() && name[j] == '#') { ++pc; ++j; }
            bool neg = false;
            if (j < name.length() && name[j] == '-') { neg = true; ++j; }
            if (j < name.length() && juce::CharacterFunctions::isDigit (name[j]))
            {
                const int oct = (name[j] - '0') * (neg ? -1 : 1);
                return juce::jlimit (0, 127, 12 * (oct + 2) + pc);
            }
        }
        return 60;
    }

    juce::AudioFormatManager formats;
    juce::CriticalSection lock;
    std::vector<Entry> entries;
    std::map<juce::String, SampleSet::Ptr> cache;
    std::map<juce::String, juce::uint32> lastUsed;
    std::atomic<SampleSet*> current { nullptr };
    juce::String currentId;
};
