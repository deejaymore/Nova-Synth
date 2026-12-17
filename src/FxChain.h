#pragma once

#include <juce_dsp/juce_dsp.h>
#include "Params.h"

// Chorus -> ping-pong delay -> reverb -> master gain -> limiter.
class FxChain
{
public:
    void prepare (double sr, int blockSize)
    {
        sampleRate = sr;
        juce::dsp::ProcessSpec spec { sr, (juce::uint32) blockSize, 2 };

        chorus.prepare (spec);
        chorus.setDepth (0.35f);
        chorus.setCentreDelay (8.0f);
        chorus.setFeedback (0.1f);

        delay.setMaximumDelayInSamples ((int) (sr * 4.0));
        delay.prepare (spec);
        delayTime.reset (sr, 0.15);
        delayTime.setCurrentAndTargetValue ((float) (sr * 0.375));

        reverb.prepare (spec);

        gain.prepare (spec);
        gain.setRampDurationSeconds (0.05);

        limiter.prepare (spec);
        limiter.setThreshold (-0.5f);
        limiter.setRelease (80.0f);
    }

    void reset()
    {
        chorus.reset();
        delay.reset();
        reverb.reset();
        gain.reset();
        limiter.reset();
    }

    // ppq: host position in beats at the start of the block, or < 0 when the host is not playing.
    void process (juce::AudioBuffer<float>& buffer, double bpm, double ppq, const ParamPointers& p)
    {
        if (buffer.getNumChannels() < 2)
            return;

        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> ctx (block);

        // Chorus
        const float space = p.mSpace->load();
        const float move  = p.mMove->load();

        const float choMix = juce::jmin (1.0f, p.choMix->load() + move * 0.5f);
        if (choMix > 0.001f)
        {
            chorus.setRate (p.choRate->load());
            chorus.setMix (choMix);
            chorus.process (ctx);
        }

        // Ping-pong delay (always runs so tails ring out when mix changes)
        static constexpr double beats[] = { 0.25, 0.5, 0.75, 1.0, 1.5, 2.0 };
        const int t = juce::jlimit (0, 5, (int) p.dlyTime->load());
        const double target = juce::jmin (sampleRate * 60.0 / juce::jmax (20.0, bpm) * beats[t], sampleRate * 3.9);
        delayTime.setTargetValue ((float) target);

        const float dlyMix = juce::jmin (1.0f, p.dlyMix->load() + space * 0.3f);
        const float fb = p.dlyFb->load();
        auto* L = buffer.getWritePointer (0);
        auto* R = buffer.getWritePointer (1);

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            delay.setDelay (delayTime.getNextValue());
            const float dl = delay.popSample (0);
            const float dr = delay.popSample (1);
            delay.pushSample (0, 0.5f * (L[i] + R[i]) * (dlyMix > 0.001f ? 1.0f : 0.0f) + dr * fb);
            delay.pushSample (1, dl * fb);
            L[i] += dl * dlyMix;
            R[i] += dr * dlyMix;
        }

        // Reverb
        const float revMix = juce::jmin (1.0f, p.revMix->load() + space * 0.45f);
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = juce::jmin (1.0f, p.revSize->load() + space * 0.3f);
        rp.damping = 0.5f;
        rp.width = 1.0f;
        rp.wetLevel = revMix;
        rp.dryLevel = 1.0f - revMix * 0.4f;
        reverb.setParameters (rp);
        reverb.process (ctx);

        // Pump: sidechain-style ducking on every beat, locked to the host grid when playing
        const float pump = p.mPump->load();
        const double beatInc = juce::jmax (20.0, bpm) / 60.0 / sampleRate;
        if (ppq >= 0.0)
            pumpPhase = ppq - std::floor (ppq);
        if (pump > 0.001f)
        {
            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                const float g = 1.0f - pump * duckShape ((float) pumpPhase);
                L[i] *= g;
                R[i] *= g;
                pumpPhase += beatInc;
                if (pumpPhase >= 1.0) pumpPhase -= 1.0;
            }
        }
        else
        {
            pumpPhase = std::fmod (pumpPhase + beatInc * buffer.getNumSamples(), 1.0);
        }

        // Output
        gain.setGainDecibels (p.master->load());
        gain.process (ctx);
        limiter.process (ctx);
    }

private:
    // 0 = no ducking, 1 = full ducking. Fast dip at the beat, recovers over ~60% of the beat.
    static float duckShape (float phase)
    {
        constexpr float attack = 0.02f, recover = 0.6f;
        if (phase < attack) return phase / attack;
        const float t = (phase - attack) / recover;
        return t >= 1.0f ? 0.0f : std::pow (1.0f - t, 1.8f);
    }

    double sampleRate = 44100.0;
    double pumpPhase = 0.0;
    juce::dsp::Chorus<float> chorus;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delay { 192000 * 4 };
    juce::SmoothedValue<float> delayTime;
    juce::dsp::Reverb reverb;
    juce::dsp::Gain<float> gain;
    juce::dsp::Limiter<float> limiter;
};
