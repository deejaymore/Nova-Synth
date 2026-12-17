#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include "Params.h"
#include "SampleLibrary.h"

struct SynthSound : public juce::SynthesiserSound
{
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

class SynthVoice : public juce::SynthesiserVoice
{
public:
    SynthVoice (const ParamPointers& p, SampleLibrary& lib) : params (p), library (lib) {}

    void prepare (double sampleRate, int blockSize)
    {
        juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) blockSize, 2 };
        for (auto& f : filters)
        {
            f.prepare (spec);
            f.reset();
        }
        ampEnv.setSampleRate (sampleRate);
        filtEnv.setSampleRate (sampleRate);
    }

    bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<SynthSound*> (s) != nullptr; }

    void startNote (int midiNote, float vel, juce::SynthesiserSound*, int pitchWheel) override
    {
        note = midiNote;
        velocityGain = 0.3f + 0.7f * vel;
        pitchWheelMoved (pitchWheel);

        for (auto& layerPhases : phases)
            for (auto& ph : layerPhases)
                ph = rng.nextFloat();

        lfoPhase = 0.0f;
        movePhase = rng.nextFloat();
        controlCounter = 0;

        // Sample layer: pick the zone for this note
        sampleSet = library.getCurrent();
        zone = nullptr;
        if (sampleSet != nullptr && params.sOn->load() > 0.5f)
        {
            const int transpose = 12 * (int) params.sOct->load() + (int) params.sSemi->load();
            zone = sampleSet->findZone (midiNote + transpose);
            if (zone != nullptr && ! zone->pitched)
                zone = sampleSet->findZone (midiNote); // kits: key picks the sample, transpose only shifts pitch
            if (zone != nullptr)
                samplePos = params.sStart->load() * (double) (zone->audio.getNumSamples() - 2);
        }

        for (auto& f : filters)
            f.reset();

        updateEnvelopes();
        ampEnv.reset();
        filtEnv.reset();
        ampEnv.noteOn();
        filtEnv.noteOn();
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff)
        {
            ampEnv.noteOff();
            filtEnv.noteOff();
        }
        else
        {
            ampEnv.reset();
            filtEnv.reset();
            releaseSample();
            clearCurrentNote();
        }
    }

    void pitchWheelMoved (int value) override { bendSemis = (float) (value - 8192) / 8192.0f * 2.0f; }
    void controllerMoved (int, int) override {}

    void renderNextBlock (juce::AudioBuffer<float>& buffer, int startSample, int numSamples) override
    {
        if (! isVoiceActive())
            return;

        const auto sr = (float) getSampleRate();
        const float move = params.mMove->load();

        // ---- read parameters once per block ----
        for (int l = 0; l < 2; ++l)
        {
            auto& lp = params.layer[l];
            auto& ls = layerState[l];
            ls.on      = lp.on->load() > 0.5f;
            ls.wave    = (int) lp.wave->load();
            ls.noteOff = (float) (12 * (int) lp.oct->load() + (int) lp.semi->load());
            ls.unison  = juce::jlimit (1, maxUnison, (int) lp.unison->load());

            const float detune = lp.detune->load() + move * 25.0f;
            const float level  = lp.level->load() / std::sqrt ((float) ls.unison);
            const float pan    = lp.pan->load();

            for (int k = 0; k < ls.unison; ++k)
            {
                const float pos = ls.unison > 1 ? (2.0f * (float) k / (float) (ls.unison - 1) - 1.0f) : 0.0f;
                ls.detuneFactor[k] = std::pow (2.0f, pos * detune / 1200.0f);
                const float p = juce::jlimit (-1.0f, 1.0f, pan + pos * 0.7f);
                const float angle = (p + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
                ls.gainL[k] = std::cos (angle) * level;
                ls.gainR[k] = std::sin (angle) * level;
            }
        }

        sampleOn = zone != nullptr && params.sOn->load() > 0.5f;
        sampleTranspose = (float) (12 * (int) params.sOct->load() + (int) params.sSemi->load());
        {
            const float level = params.sLevel->load() * sampleBoost;
            const float pan = params.sPan->load();
            sampleGainL = level * juce::jmin (1.0f, 1.0f - pan);
            sampleGainR = level * juce::jmin (1.0f, 1.0f + pan);
        }

        const int filterType = (int) params.fType->load();
        const float q = 0.707f * std::pow (17.0f, params.fReso->load());
        setFilterType (filterType);
        filters[0].setResonance (q);
        filters[1].setResonance (q);
        filters[2].setResonance (0.707f);
        filters[3].setResonance (0.707f);

        cutoffBase  = params.fCutoff->load();
        envAmt      = params.fEnvAmt->load();
        keyTrack    = params.fKey->load();
        lfoDest     = (int) params.lfoDest->load();
        lfoAmt      = params.lfoAmt->load();
        brightOct   = (params.mBright->load() - 0.5f) * 8.0f;  // +-4 octaves
        moveAmt     = move;
        const float lfoInc  = params.lfoRate->load() / sr;
        const float moveInc = 0.23f / sr;

        updateEnvelopes();

        auto* outL = buffer.getWritePointer (0, startSample);
        auto* outR = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1, startSample) : nullptr;

        for (int i = 0; i < numSamples; ++i)
        {
            const float ae = ampEnv.getNextSample();
            const float fe = filtEnv.getNextSample();

            lfoPhase += lfoInc;
            if (lfoPhase >= 1.0f) lfoPhase -= 1.0f;
            movePhase += moveInc;
            if (movePhase >= 1.0f) movePhase -= 1.0f;

            if (--controlCounter <= 0)
            {
                controlCounter = controlInterval;
                const float lfo = std::sin (juce::MathConstants<float>::twoPi * lfoPhase);
                const float mlfo = std::sin (juce::MathConstants<float>::twoPi * movePhase);
                updateControl (fe, lfo, mlfo, sr, filterType);
            }

            float l = 0.0f, r = 0.0f;

            for (int li = 0; li < 2; ++li)
            {
                auto& ls = layerState[li];
                if (! ls.on)
                    continue;

                for (int k = 0; k < ls.unison; ++k)
                {
                    float& ph = phases[li][k];
                    const float inc = ls.inc[k];
                    const float s = oscillator (ls.wave, ph, inc);
                    l += s * ls.gainL[k];
                    r += s * ls.gainR[k];
                    ph += inc;
                    if (ph >= 1.0f) ph -= 1.0f;
                }
            }

            if (sampleOn)
            {
                const int len = zone->audio.getNumSamples() - 2;
                const int idx = (int) samplePos;
                if (idx < len)
                {
                    const float frac = (float) (samplePos - idx);
                    const float* dL = zone->audio.getReadPointer (0);
                    const float* dR = zone->audio.getReadPointer (1);
                    l += (dL[idx] + (dL[idx + 1] - dL[idx]) * frac) * sampleGainL;
                    r += (dR[idx] + (dR[idx + 1] - dR[idx]) * frac) * sampleGainR;
                    samplePos += sampleInc;
                }
            }

            l = filterSample (0, l, filterType);
            r = filterSample (1, r, filterType);

            const float amp = ae * velocityGain * ampLfo * voiceGain;

            if (outR != nullptr)
            {
                outL[i] += l * amp;
                outR[i] += r * amp;
            }
            else
            {
                outL[i] += 0.5f * (l + r) * amp;
            }

            if (! ampEnv.isActive())
            {
                releaseSample();
                clearCurrentNote();
                break;
            }
        }
    }

private:
    static constexpr int maxUnison = 7;
    static constexpr int controlInterval = 8;
    static constexpr float voiceGain = 0.25f;
    static constexpr float sampleBoost = 2.0f;

    struct LayerState
    {
        bool on = false;
        int wave = 1;
        float noteOff = 0.0f;  // note offset in semitones
        int unison = 1;
        float detuneFactor[maxUnison] {};
        float gainL[maxUnison] {};
        float gainR[maxUnison] {};
        float inc[maxUnison] {};
    };

    void releaseSample()
    {
        zone = nullptr;
        sampleSet = nullptr;
        sampleOn = false;
    }

    static float polyBlep (float t, float dt)
    {
        if (t < dt)        { t /= dt; return t + t - t * t - 1.0f; }
        if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
        return 0.0f;
    }

    float oscillator (int wave, float t, float dt)
    {
        switch (wave)
        {
            case Choices::Sine:     return std::sin (juce::MathConstants<float>::twoPi * t);
            case Choices::Saw:      return 2.0f * t - 1.0f - polyBlep (t, dt);
            case Choices::Square:
            {
                float v = t < 0.5f ? 1.0f : -1.0f;
                float t2 = t + 0.5f;
                if (t2 >= 1.0f) t2 -= 1.0f;
                return v + polyBlep (t, dt) - polyBlep (t2, dt);
            }
            case Choices::Triangle: return 4.0f * std::abs (t - 0.5f) - 1.0f;
            case Choices::Noise:    return rng.nextFloat() * 2.0f - 1.0f;
            default:                return 0.0f;
        }
    }

    void setFilterType (int type)
    {
        using T = juce::dsp::StateVariableTPTFilterType;
        const T t = type == Choices::HP12 ? T::highpass : (type == Choices::BP12 ? T::bandpass : T::lowpass);
        if (t != currentFilterType)
        {
            currentFilterType = t;
            for (auto& f : filters)
                f.setType (t);
        }
    }

    float filterSample (int ch, float x, int type)
    {
        x = filters[ch].processSample (ch, x);
        if (type == Choices::LP24)
            x = filters[ch + 2].processSample (ch, x);
        return x;
    }

    void updateControl (float fe, float lfo, float mlfo, float sr, int filterType)
    {
        const float pitchMod = bendSemis + (lfoDest == Choices::LfoPitch ? lfo * lfoAmt * 12.0f : 0.0f);

        for (auto& ls : layerState)
        {
            if (! ls.on) continue;
            const float n = (float) note + ls.noteOff + pitchMod;
            const float freq = 440.0f * std::pow (2.0f, (n - 69.0f) / 12.0f);
            for (int k = 0; k < ls.unison; ++k)
                ls.inc[k] = juce::jmin (0.45f, freq * ls.detuneFactor[k] / sr);
        }

        if (sampleOn)
        {
            const float semis = zone->pitched ? ((float) note + sampleTranspose - (float) zone->root + pitchMod)
                                              : (sampleTranspose + pitchMod);
            sampleInc = std::pow (2.0, (double) semis / 12.0) * zone->sampleRate / (double) sr;
        }

        float octaves = envAmt * fe * 6.0f + keyTrack * ((float) note - 60.0f) / 12.0f + brightOct
                        + mlfo * moveAmt * 1.5f;
        if (lfoDest == Choices::LfoCutoff)
            octaves += lfo * lfoAmt * 3.0f;

        const float cutoff = juce::jlimit (20.0f, sr * 0.45f, cutoffBase * std::pow (2.0f, octaves));
        filters[0].setCutoffFrequency (cutoff);
        filters[1].setCutoffFrequency (cutoff);
        if (filterType == Choices::LP24)
        {
            filters[2].setCutoffFrequency (cutoff);
            filters[3].setCutoffFrequency (cutoff);
        }

        ampLfo = lfoDest == Choices::LfoAmp ? 1.0f - lfoAmt * (0.5f + 0.5f * lfo) : 1.0f;
    }

    void updateEnvelopes()
    {
        ampEnv.setParameters ({ params.ampA->load(), params.ampD->load(), params.ampS->load(), params.ampR->load() });
        filtEnv.setParameters ({ params.feA->load(), params.feD->load(), params.feS->load(), params.feR->load() });
    }

    const ParamPointers& params;
    SampleLibrary& library;
    juce::Random rng;

    LayerState layerState[2];
    float phases[2][maxUnison] {};

    SampleSet::Ptr sampleSet;               // keeps the instrument alive while the note plays
    const SampleSet::Zone* zone = nullptr;
    double samplePos = 0.0, sampleInc = 1.0;
    bool sampleOn = false;
    float sampleTranspose = 0.0f, sampleGainL = 1.0f, sampleGainR = 1.0f;

    // [0],[1] = stage 1 (L, R); [2],[3] = stage 2 for LP24. Each filter uses one channel index.
    juce::dsp::StateVariableTPTFilter<float> filters[4];
    juce::dsp::StateVariableTPTFilterType currentFilterType = juce::dsp::StateVariableTPTFilterType::lowpass;

    juce::ADSR ampEnv, filtEnv;

    int note = 60;
    float velocityGain = 1.0f;
    float bendSemis = 0.0f;
    float lfoPhase = 0.0f, movePhase = 0.0f;
    int controlCounter = 0;

    float cutoffBase = 8000.0f, envAmt = 0.0f, keyTrack = 0.0f, lfoAmt = 0.0f, ampLfo = 1.0f;
    float brightOct = 0.0f, moveAmt = 0.0f;
    int lfoDest = 0;
};
