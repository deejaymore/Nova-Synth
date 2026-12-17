#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "Params.h"

// Turns held notes into a tempo-synced note sequence. Runs on the audio thread.
class Arpeggiator
{
public:
    void prepare (double sr)
    {
        sampleRate = sr;
        held.reserve (128);
        sequence.reserve (128 * 4);
        reset();
    }

    void reset()
    {
        held.clear();
        currentNote = -1;
        stepCounter = 0;
        gateCounter = 0;
        stepIndex = 0;
        wasOn = false;
    }

    void process (juce::MidiBuffer& midi, int numSamples, double bpm,
                  bool on, int mode, int rate, int octaves, float gate)
    {
        if (! on)
        {
            if (wasOn)
            {
                juce::MidiBuffer out;
                if (currentNote >= 0)
                    out.addEvent (juce::MidiMessage::noteOff (1, currentNote), 0);
                for (const auto m : midi)
                    out.addEvent (m.getMessage(), m.samplePosition);
                midi.swapWith (out);
                reset();
            }
            return;
        }

        static constexpr double beats[] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125 };
        const int stepLen = juce::jmax (1, (int) (sampleRate * 60.0 / juce::jmax (20.0, bpm)
                                                   * beats[juce::jlimit (0, 5, rate)]));

        juce::MidiBuffer out;
        if (! wasOn)
        {
            out.addEvent (juce::MidiMessage::allNotesOff (1), 0);
            wasOn = true;
        }

        auto it = midi.cbegin();
        const auto end = midi.cend();

        for (int i = 0; i < numSamples; ++i)
        {
            for (; it != end && (*it).samplePosition <= i; ++it)
            {
                const auto m = (*it).getMessage();
                if (m.isNoteOn())       addHeld (m.getNoteNumber(), m.getVelocity());
                else if (m.isNoteOff()) removeHeld (m.getNoteNumber());
                else                    out.addEvent (m, i);
            }

            if (currentNote >= 0 && --gateCounter <= 0)
            {
                out.addEvent (juce::MidiMessage::noteOff (1, currentNote), i);
                currentNote = -1;
            }

            if (held.empty())
            {
                stepCounter = 0;
                stepIndex = 0;
                continue;
            }

            if (--stepCounter <= 0)
            {
                if (currentNote >= 0)
                {
                    out.addEvent (juce::MidiMessage::noteOff (1, currentNote), i);
                    currentNote = -1;
                }

                const int n = nextNote (mode, juce::jlimit (1, 4, octaves));
                if (n >= 0 && n < 128)
                {
                    out.addEvent (juce::MidiMessage::noteOn (1, n, (juce::uint8) velocity), i);
                    currentNote = n;
                    gateCounter = juce::jmax (1, (int) (stepLen * gate));
                }
                stepCounter = stepLen;
            }
        }

        midi.swapWith (out);
    }

private:
    void addHeld (int n, int vel)
    {
        velocity = juce::jmax (1, vel);
        if (std::find (held.begin(), held.end(), n) == held.end())
        {
            held.push_back (n);
            std::sort (held.begin(), held.end());
        }
    }

    void removeHeld (int n)
    {
        held.erase (std::remove (held.begin(), held.end(), n), held.end());
    }

    int nextNote (int mode, int octaves)
    {
        sequence.clear();
        for (int o = 0; o < octaves; ++o)
            for (int n : held)
                sequence.push_back (n + 12 * o);

        const int size = (int) sequence.size();
        if (size == 0)
            return -1;

        int idx = 0;
        switch (mode)
        {
            case Choices::ArpDown:   idx = size - 1 - (stepIndex % size); break;
            case Choices::ArpUpDown:
            {
                const int period = size > 1 ? 2 * size - 2 : 1;
                const int p = stepIndex % period;
                idx = p < size ? p : period - p;
                break;
            }
            case Choices::ArpRandom: idx = rng.nextInt (size); break;
            case Choices::ArpUp:
            default:                 idx = stepIndex % size; break;
        }

        ++stepIndex;
        return sequence[(size_t) idx];
    }

    double sampleRate = 44100.0;
    std::vector<int> held, sequence;
    juce::Random rng;
    int currentNote = -1, stepCounter = 0, gateCounter = 0, stepIndex = 0, velocity = 100;
    bool wasOn = false;
};
