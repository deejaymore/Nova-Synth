#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace Choices
{
    enum Wave { Sine, Saw, Square, Triangle, Noise };
    enum FilterType { LP12, LP24, HP12, BP12 };
    enum LfoDest { LfoOff, LfoCutoff, LfoPitch, LfoAmp };
    enum ArpMode { ArpUp, ArpDown, ArpUpDown, ArpRandom };
}

// Fast access to raw parameter values from the audio thread.
struct ParamPointers
{
    struct Layer
    {
        std::atomic<float>* on = nullptr;
        std::atomic<float>* wave = nullptr;
        std::atomic<float>* oct = nullptr;
        std::atomic<float>* semi = nullptr;
        std::atomic<float>* unison = nullptr;
        std::atomic<float>* detune = nullptr;
        std::atomic<float>* level = nullptr;
        std::atomic<float>* pan = nullptr;
    };

    Layer layer[2];

    // Sample layer
    std::atomic<float>* sOn = nullptr;
    std::atomic<float>* sOct = nullptr;
    std::atomic<float>* sSemi = nullptr;
    std::atomic<float>* sLevel = nullptr;
    std::atomic<float>* sPan = nullptr;
    std::atomic<float>* sStart = nullptr;

    // Macros
    std::atomic<float>* mBright = nullptr;
    std::atomic<float>* mMove = nullptr;
    std::atomic<float>* mSpace = nullptr;
    std::atomic<float>* mPump = nullptr;

    std::atomic<float>* fType = nullptr;
    std::atomic<float>* fCutoff = nullptr;
    std::atomic<float>* fReso = nullptr;
    std::atomic<float>* fEnvAmt = nullptr;
    std::atomic<float>* fKey = nullptr;

    std::atomic<float>* ampA = nullptr;
    std::atomic<float>* ampD = nullptr;
    std::atomic<float>* ampS = nullptr;
    std::atomic<float>* ampR = nullptr;

    std::atomic<float>* feA = nullptr;
    std::atomic<float>* feD = nullptr;
    std::atomic<float>* feS = nullptr;
    std::atomic<float>* feR = nullptr;

    std::atomic<float>* lfoRate = nullptr;
    std::atomic<float>* lfoDest = nullptr;
    std::atomic<float>* lfoAmt = nullptr;

    std::atomic<float>* arpOn = nullptr;
    std::atomic<float>* arpMode = nullptr;
    std::atomic<float>* arpRate = nullptr;
    std::atomic<float>* arpOct = nullptr;
    std::atomic<float>* arpGate = nullptr;

    std::atomic<float>* choMix = nullptr;
    std::atomic<float>* choRate = nullptr;
    std::atomic<float>* dlyMix = nullptr;
    std::atomic<float>* dlyTime = nullptr;
    std::atomic<float>* dlyFb = nullptr;
    std::atomic<float>* revMix = nullptr;
    std::atomic<float>* revSize = nullptr;
    std::atomic<float>* master = nullptr;

    void init (juce::AudioProcessorValueTreeState& state);
};

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
