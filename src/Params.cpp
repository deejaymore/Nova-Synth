#include "Params.h"

using namespace juce;

namespace
{
    String fmtSeconds (float v, int)  { return v < 1.0f ? String (roundToInt (v * 1000.0f)) + " ms" : String (v, 2) + " s"; }
    String fmtHz (float v, int)       { return v >= 1000.0f ? String (v / 1000.0f, 1) + " kHz" : String (v, v < 10.0f ? 2 : 0) + " Hz"; }
    String fmtPercent (float v, int)  { return String (roundToInt (v * 100.0f)) + " %"; }
    String fmtBipolar (float v, int)  { return (v > 0.0f ? "+" : "") + String (roundToInt (v * 100.0f)) + " %"; }
    String fmtMacroBipolar (float v, int) { const int p = roundToInt ((v - 0.5f) * 200.0f); return (p > 0 ? "+" : "") + String (p) + " %"; }
    String fmtCents (float v, int)    { return String (roundToInt (v)) + " ct"; }
    String fmtDb (float v, int)       { return String (v, 1) + " dB"; }
    String fmtPan (float v, int)
    {
        if (std::abs (v) < 0.01f) return "C";
        return String (roundToInt (std::abs (v) * 100.0f)) + (v < 0 ? " L" : " R");
    }

    NormalisableRange<float> skewed (float lo, float hi, float centre)
    {
        NormalisableRange<float> r (lo, hi);
        r.setSkewForCentre (centre);
        return r;
    }
}

void ParamPointers::init (AudioProcessorValueTreeState& s)
{
    auto get = [&s] (const String& id)
    {
        auto* p = s.getRawParameterValue (id);
        jassert (p != nullptr);
        return p;
    };

    const char* prefixes[] = { "a_", "b_" };
    for (int i = 0; i < 2; ++i)
    {
        const String pre (prefixes[i]);
        layer[i].on     = get (pre + "on");
        layer[i].wave   = get (pre + "wave");
        layer[i].oct    = get (pre + "oct");
        layer[i].semi   = get (pre + "semi");
        layer[i].unison = get (pre + "unison");
        layer[i].detune = get (pre + "detune");
        layer[i].level  = get (pre + "level");
        layer[i].pan    = get (pre + "pan");
    }

    sOn = get ("s_on"); sOct = get ("s_oct"); sSemi = get ("s_semi");
    sLevel = get ("s_level"); sPan = get ("s_pan"); sStart = get ("s_start");
    mBright = get ("m_bright"); mMove = get ("m_move"); mSpace = get ("m_space"); mPump = get ("m_pump");

    fType = get ("f_type");   fCutoff = get ("f_cutoff"); fReso = get ("f_reso");
    fEnvAmt = get ("f_envamt"); fKey = get ("f_key");
    ampA = get ("amp_a"); ampD = get ("amp_d"); ampS = get ("amp_s"); ampR = get ("amp_r");
    feA = get ("fe_a");   feD = get ("fe_d");   feS = get ("fe_s");   feR = get ("fe_r");
    lfoRate = get ("lfo_rate"); lfoDest = get ("lfo_dest"); lfoAmt = get ("lfo_amt");
    arpOn = get ("arp_on"); arpMode = get ("arp_mode"); arpRate = get ("arp_rate");
    arpOct = get ("arp_oct"); arpGate = get ("arp_gate");
    choMix = get ("cho_mix"); choRate = get ("cho_rate");
    dlyMix = get ("dly_mix"); dlyTime = get ("dly_time"); dlyFb = get ("dly_fb");
    revMix = get ("rev_mix"); revSize = get ("rev_size");
    master = get ("master");
}

AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    AudioProcessorValueTreeState::ParameterLayout layout;

    auto addFloat = [&layout] (const String& id, const String& name, NormalisableRange<float> range, float def,
                               String (*fmt) (float, int))
    {
        layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, range, def,
                        AudioParameterFloatAttributes().withStringFromValueFunction (fmt)));
    };
    auto addChoice = [&layout] (const String& id, const String& name, const StringArray& choices, int def)
    {
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, choices, def));
    };
    auto addInt = [&layout] (const String& id, const String& name, int lo, int hi, int def)
    {
        layout.add (std::make_unique<AudioParameterInt> (ParameterID { id, 1 }, name, lo, hi, def));
    };
    auto addBool = [&layout] (const String& id, const String& name, bool def)
    {
        layout.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def));
    };

    const StringArray waves { "Sine", "Saw", "Square", "Triangle", "Noise" };

    for (int i = 0; i < 2; ++i)
    {
        const String pre = i == 0 ? "a_" : "b_";
        const String nm  = i == 0 ? "Osc A " : "Osc B ";
        addBool   (pre + "on",     nm + "On",     i == 0);
        addChoice (pre + "wave",   nm + "Wave",   waves, i == 0 ? Choices::Saw : Choices::Square);
        addInt    (pre + "oct",    nm + "Octave", -3, 3, 0);
        addInt    (pre + "semi",   nm + "Semi",   -12, 12, 0);
        addInt    (pre + "unison", nm + "Unison", 1, 7, 1);
        addFloat  (pre + "detune", nm + "Detune", { 0.0f, 100.0f }, i == 0 ? 15.0f : 10.0f, fmtCents);
        addFloat  (pre + "level",  nm + "Level",  { 0.0f, 1.0f }, i == 0 ? 0.8f : 0.6f, fmtPercent);
        addFloat  (pre + "pan",    nm + "Pan",    { -1.0f, 1.0f }, 0.0f, fmtPan);
    }

    addBool   ("s_on",    "Sample On", false);
    addInt    ("s_oct",   "Sample Octave", -3, 3, 0);
    addInt    ("s_semi",  "Sample Semi", -12, 12, 0);
    addFloat  ("s_level", "Sample Level", { 0.0f, 1.0f }, 0.8f, fmtPercent);
    addFloat  ("s_pan",   "Sample Pan", { -1.0f, 1.0f }, 0.0f, fmtPan);
    addFloat  ("s_start", "Sample Start", { 0.0f, 0.9f }, 0.0f, fmtPercent);

    addFloat  ("m_bright", "Macro Brillo",     { 0.0f, 1.0f }, 0.5f, fmtMacroBipolar);
    addFloat  ("m_move",   "Macro Movimiento", { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addFloat  ("m_space",  "Macro Espacio",    { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addFloat  ("m_pump",   "Macro Bombeo",     { 0.0f, 1.0f }, 0.0f, fmtPercent);

    addChoice ("f_type",   "Filter Type",   { "LP 12", "LP 24", "HP 12", "BP 12" }, Choices::LP24);
    addFloat  ("f_cutoff", "Cutoff",        skewed (20.0f, 20000.0f, 1000.0f), 8000.0f, fmtHz);
    addFloat  ("f_reso",   "Resonance",     { 0.0f, 1.0f }, 0.2f, fmtPercent);
    addFloat  ("f_envamt", "Filter Env",    { -1.0f, 1.0f }, 0.0f, fmtBipolar);
    addFloat  ("f_key",    "Key Track",     { 0.0f, 1.0f }, 0.3f, fmtPercent);

    addFloat  ("amp_a", "Amp Attack",  skewed (0.001f, 10.0f, 0.5f), 0.005f, fmtSeconds);
    addFloat  ("amp_d", "Amp Decay",   skewed (0.001f, 10.0f, 0.5f), 0.3f, fmtSeconds);
    addFloat  ("amp_s", "Amp Sustain", { 0.0f, 1.0f }, 0.8f, fmtPercent);
    addFloat  ("amp_r", "Amp Release", skewed (0.001f, 15.0f, 0.8f), 0.3f, fmtSeconds);

    addFloat  ("fe_a", "Flt Attack",  skewed (0.001f, 10.0f, 0.5f), 0.005f, fmtSeconds);
    addFloat  ("fe_d", "Flt Decay",   skewed (0.001f, 10.0f, 0.5f), 0.4f, fmtSeconds);
    addFloat  ("fe_s", "Flt Sustain", { 0.0f, 1.0f }, 0.5f, fmtPercent);
    addFloat  ("fe_r", "Flt Release", skewed (0.001f, 15.0f, 0.8f), 0.4f, fmtSeconds);

    addFloat  ("lfo_rate", "LFO Rate",   skewed (0.05f, 20.0f, 2.0f), 4.0f, fmtHz);
    addChoice ("lfo_dest", "LFO Target", { "Off", "Cutoff", "Pitch", "Volume" }, Choices::LfoOff);
    addFloat  ("lfo_amt",  "LFO Amount", { 0.0f, 1.0f }, 0.3f, fmtPercent);

    addBool   ("arp_on",   "Arp On", false);
    addChoice ("arp_mode", "Arp Mode",   { "Up", "Down", "Up/Down", "Random" }, Choices::ArpUp);
    addChoice ("arp_rate", "Arp Rate",   { "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32" }, 3);
    addInt    ("arp_oct",  "Arp Octaves", 1, 4, 1);
    addFloat  ("arp_gate", "Arp Gate",   { 0.05f, 1.0f }, 0.6f, fmtPercent);

    addFloat  ("cho_mix",  "Chorus Mix",  { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addFloat  ("cho_rate", "Chorus Rate", skewed (0.05f, 5.0f, 0.8f), 0.8f, fmtHz);
    addFloat  ("dly_mix",  "Delay Mix",   { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addChoice ("dly_time", "Delay Time",  { "1/16", "1/8", "1/8D", "1/4", "1/4D", "1/2" }, 2);
    addFloat  ("dly_fb",   "Delay Feedback", { 0.0f, 0.9f }, 0.35f, fmtPercent);
    addFloat  ("rev_mix",  "Reverb Mix",  { 0.0f, 1.0f }, 0.15f, fmtPercent);
    addFloat  ("rev_size", "Reverb Size", { 0.0f, 1.0f }, 0.6f, fmtPercent);
    addFloat  ("master",   "Master",      { -48.0f, 6.0f }, -6.0f, fmtDb);

    return layout;
}
