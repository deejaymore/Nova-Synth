#include "Presets.h"

// Choice indices
// wave: 0 Sine, 1 Saw, 2 Square, 3 Triangle, 4 Noise
// f_type: 0 LP12, 1 LP24, 2 HP12, 3 BP12
// lfo_dest: 0 Off, 1 Cutoff, 2 Pitch, 3 Volume
// arp_mode: 0 Up, 1 Down, 2 Up/Down, 3 Random
// arp_rate: 0 1/4, 1 1/8, 2 1/8T, 3 1/16, 4 1/16T, 5 1/32
// dly_time: 0 1/16, 1 1/8, 2 1/8D, 3 1/4, 4 1/4D, 5 1/2

const std::vector<FactoryPreset>& getFactoryPresets()
{
    static const std::vector<FactoryPreset> presets =
    {
        { "Init", "Init", "General", "", {} },

        // ---------------- LEADS ----------------
        { "Super Lead", "Lead", "General", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 25 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 3 }, { "b_detune", 12 }, { "b_level", 0.4f },
            { "f_cutoff", 6000 }, { "f_reso", 0.25f }, { "f_envamt", 0.3f },
            { "amp_a", 0.003f }, { "amp_d", 0.2f }, { "amp_s", 0.9f }, { "amp_r", 0.25f },
            { "cho_mix", 0.2f }, { "dly_mix", 0.25f }, { "rev_mix", 0.2f } } },

        { "Trance Lead", "Lead", "General", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 35 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 5 }, { "b_detune", 20 }, { "b_level", 0.5f },
            { "f_cutoff", 4500 }, { "f_reso", 0.3f }, { "f_envamt", 0.35f }, { "fe_d", 0.3f }, { "fe_s", 0.3f },
            { "amp_s", 0.9f }, { "amp_r", 0.3f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.3f } } },

        { "Square Lead", "Lead", "General", "", {
            { "a_wave", 2 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_unison", 2 }, { "b_detune", 8 }, { "b_level", 0.3f },
            { "f_cutoff", 3000 }, { "f_reso", 0.4f }, { "f_envamt", 0.4f }, { "fe_d", 0.25f }, { "fe_s", 0.2f },
            { "lfo_dest", 2 }, { "lfo_rate", 5.5f }, { "lfo_amt", 0.02f },
            { "dly_mix", 0.2f } } },

        { "Sine Whistle", "Lead", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_cutoff", 12000 }, { "amp_a", 0.02f },
            { "lfo_dest", 2 }, { "lfo_rate", 5.0f }, { "lfo_amt", 0.02f },
            { "dly_mix", 0.25f }, { "rev_mix", 0.3f } } },

        { "Acid Lead", "Lead", "General", "", {
            { "a_wave", 1 },
            { "f_cutoff", 600 }, { "f_reso", 0.75f }, { "f_envamt", 0.7f }, { "f_key", 0.5f },
            { "fe_d", 0.2f }, { "fe_s", 0.1f },
            { "amp_s", 0.8f }, { "amp_r", 0.1f },
            { "dly_mix", 0.2f } } },

        // ---------------- PADS ----------------
        { "Supersaw Pad", "Pad", "General", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 30 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 5 }, { "b_detune", 25 }, { "b_level", 0.5f },
            { "f_cutoff", 3500 }, { "f_reso", 0.15f },
            { "amp_a", 0.8f }, { "amp_d", 1.0f }, { "amp_s", 0.9f }, { "amp_r", 1.8f },
            { "cho_mix", 0.4f }, { "rev_mix", 0.5f }, { "rev_size", 0.85f } } },

        { "Warm Pad", "Pad", "General", "", {
            { "a_wave", 3 }, { "a_unison", 3 }, { "a_detune", 12 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 3 }, { "b_detune", 10 }, { "b_level", 0.4f },
            { "f_cutoff", 1800 }, { "f_reso", 0.1f }, { "f_envamt", 0.25f },
            { "fe_a", 1.5f }, { "fe_d", 2.0f }, { "fe_s", 0.6f },
            { "amp_a", 1.2f }, { "amp_s", 1.0f }, { "amp_r", 2.5f },
            { "cho_mix", 0.5f }, { "rev_mix", 0.55f }, { "rev_size", 0.9f } } },

        { "Dark Strings", "Pad", "General", "", {
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 18 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 3 }, { "b_level", 0.5f },
            { "f_cutoff", 1200 }, { "f_reso", 0.2f },
            { "amp_a", 0.6f }, { "amp_s", 1.0f }, { "amp_r", 1.5f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.3f }, { "lfo_amt", 0.3f },
            { "cho_mix", 0.3f }, { "rev_mix", 0.5f } } },

        { "Glass Pad", "Pad", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_unison", 3 }, { "b_detune", 10 }, { "b_level", 0.35f },
            { "f_cutoff", 5000 },
            { "amp_a", 0.9f }, { "amp_s", 1.0f }, { "amp_r", 2.0f },
            { "cho_mix", 0.4f }, { "dly_mix", 0.25f }, { "rev_mix", 0.6f }, { "rev_size", 0.9f } } },

        { "Wide Choir", "Pad", "General", "", {
            { "a_wave", 3 }, { "a_unison", 7 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_type", 3 }, { "f_cutoff", 1500 }, { "f_reso", 0.3f }, { "f_key", 0.6f },
            { "amp_a", 0.7f }, { "amp_s", 1.0f }, { "amp_r", 2.0f },
            { "cho_mix", 0.6f }, { "rev_mix", 0.6f } } },

        { "Evolving", "Pad", "General", "", {
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 22 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_unison", 3 }, { "b_level", 0.35f },
            { "f_cutoff", 900 }, { "f_reso", 0.35f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.15f }, { "lfo_amt", 0.7f },
            { "amp_a", 1.5f }, { "amp_s", 1.0f }, { "amp_r", 3.0f },
            { "dly_mix", 0.25f }, { "rev_mix", 0.6f } } },

        // ---------------- BASS ----------------
        { "Reese Bass", "Bass", "General", "", {
            { "a_wave", 1 }, { "a_oct", -1 }, { "a_unison", 5 }, { "a_detune", 18 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 3 }, { "b_detune", 30 }, { "b_level", 0.6f },
            { "f_cutoff", 900 }, { "f_reso", 0.25f }, { "f_key", 0.0f },
            { "amp_a", 0.003f }, { "amp_s", 1.0f }, { "amp_r", 0.1f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.4f }, { "lfo_amt", 0.3f },
            { "rev_mix", 0.0f } } },

        { "Sub Bass", "Bass", "General", "", {
            { "a_wave", 0 }, { "a_oct", -1 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", -1 }, { "b_level", 0.25f },
            { "f_cutoff", 400 }, { "f_reso", 0.0f }, { "f_key", 0.0f },
            { "amp_a", 0.003f }, { "amp_s", 1.0f }, { "amp_r", 0.08f },
            { "rev_mix", 0.0f } } },

        { "Pluck Bass", "Bass", "General", "", {
            { "a_wave", 1 }, { "a_oct", -1 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", -1 }, { "b_level", 0.5f },
            { "f_cutoff", 300 }, { "f_reso", 0.35f }, { "f_envamt", 0.6f },
            { "fe_a", 0.001f }, { "fe_d", 0.18f }, { "fe_s", 0.0f },
            { "amp_d", 0.3f }, { "amp_s", 0.5f }, { "amp_r", 0.1f },
            { "rev_mix", 0.0f } } },

        { "Acid Bass", "Bass", "General", "", {
            { "a_wave", 1 }, { "a_oct", -1 },
            { "f_cutoff", 350 }, { "f_reso", 0.8f }, { "f_envamt", 0.65f }, { "fe_d", 0.15f }, { "fe_s", 0.05f },
            { "amp_s", 1.0f }, { "amp_r", 0.05f },
            { "dly_mix", 0.15f }, { "rev_mix", 0.0f } } },

        { "Wobble Bass", "Bass", "General", "", {
            { "a_wave", 1 }, { "a_oct", -1 }, { "a_unison", 3 }, { "a_detune", 15 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", -1 }, { "b_level", 0.6f },
            { "f_cutoff", 500 }, { "f_reso", 0.45f }, { "f_key", 0.0f },
            { "lfo_dest", 1 }, { "lfo_rate", 3.0f }, { "lfo_amt", 0.8f },
            { "amp_s", 1.0f }, { "amp_r", 0.1f },
            { "rev_mix", 0.0f } } },

        { "Big Room Bass", "Bass", "General", "", {
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 3 }, { "b_level", 0.7f },
            { "f_cutoff", 2500 }, { "f_reso", 0.2f }, { "f_envamt", 0.3f }, { "fe_d", 0.25f }, { "fe_s", 0.3f },
            { "amp_s", 1.0f }, { "amp_r", 0.15f },
            { "rev_mix", 0.15f } } },

        // ---------------- PLUCKS ----------------
        { "Classic Pluck", "Pluck", "General", "", {
            { "a_wave", 1 }, { "a_unison", 3 }, { "a_detune", 15 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_cutoff", 400 }, { "f_reso", 0.3f }, { "f_envamt", 0.75f }, { "fe_d", 0.25f }, { "fe_s", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.5f }, { "amp_s", 0.0f }, { "amp_r", 0.4f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.3f } } },

        { "Bell Pluck", "Pluck", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", 2 }, { "b_semi", 7 }, { "b_level", 0.3f },
            { "f_cutoff", 9000 },
            { "amp_d", 1.2f }, { "amp_s", 0.0f }, { "amp_r", 1.0f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.4f } } },

        { "Supersaw Pluck", "Pluck", "General", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 30 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 5 }, { "b_level", 0.4f },
            { "f_cutoff", 600 }, { "f_reso", 0.2f }, { "f_envamt", 0.7f }, { "fe_d", 0.3f }, { "fe_s", 0.0f },
            { "amp_d", 0.45f }, { "amp_s", 0.0f }, { "amp_r", 0.35f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.35f } } },

        { "Marimba", "Pluck", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", 2 }, { "b_level", 0.25f },
            { "f_cutoff", 4000 }, { "f_envamt", 0.3f }, { "fe_d", 0.1f }, { "fe_s", 0.0f },
            { "amp_d", 0.35f }, { "amp_s", 0.0f }, { "amp_r", 0.3f },
            { "rev_mix", 0.25f } } },

        { "Future Pluck", "Pluck", "General", "", {
            { "a_wave", 2 }, { "a_unison", 3 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 3 }, { "b_level", 0.4f },
            { "f_cutoff", 800 }, { "f_reso", 0.4f }, { "f_envamt", 0.6f }, { "fe_d", 0.2f }, { "fe_s", 0.0f },
            { "amp_d", 0.3f }, { "amp_s", 0.0f }, { "amp_r", 0.25f },
            { "cho_mix", 0.3f }, { "dly_mix", 0.35f }, { "rev_mix", 0.3f } } },

        // ---------------- KEYS ----------------
        { "E-Piano", "Keys", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_cutoff", 3500 }, { "f_envamt", 0.3f }, { "fe_d", 0.8f }, { "fe_s", 0.2f },
            { "amp_a", 0.003f }, { "amp_d", 1.5f }, { "amp_s", 0.3f }, { "amp_r", 0.5f },
            { "lfo_dest", 3 }, { "lfo_rate", 4.0f }, { "lfo_amt", 0.2f },
            { "cho_mix", 0.3f }, { "rev_mix", 0.25f } } },

        { "Organ", "Keys", "General", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", 1 }, { "b_level", 0.5f },
            { "f_cutoff", 6000 },
            { "amp_a", 0.005f }, { "amp_s", 1.0f }, { "amp_r", 0.08f },
            { "lfo_dest", 2 }, { "lfo_rate", 6.0f }, { "lfo_amt", 0.01f },
            { "cho_mix", 0.5f }, { "rev_mix", 0.25f } } },

        { "Stab Chord", "Keys", "General", "", {
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", -1 }, { "b_level", 0.4f },
            { "f_cutoff", 2000 }, { "f_reso", 0.25f }, { "f_envamt", 0.4f }, { "fe_d", 0.2f }, { "fe_s", 0.1f },
            { "amp_d", 0.25f }, { "amp_s", 0.2f }, { "amp_r", 0.2f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.35f } } },

        { "House Piano", "Keys", "General", "", {
            { "a_wave", 3 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.25f },
            { "f_cutoff", 2500 }, { "f_envamt", 0.45f }, { "fe_d", 0.5f }, { "fe_s", 0.1f },
            { "amp_d", 0.9f }, { "amp_s", 0.15f }, { "amp_r", 0.3f },
            { "rev_mix", 0.3f } } },

        // ---------------- ARPS ----------------
        { "Trance Arp", "Arp", "General", "", {
            { "arp_on", 1 }, { "arp_mode", 0 }, { "arp_rate", 3 }, { "arp_oct", 2 }, { "arp_gate", 0.5f },
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_cutoff", 1500 }, { "f_reso", 0.3f }, { "f_envamt", 0.5f }, { "fe_d", 0.15f }, { "fe_s", 0.1f },
            { "amp_d", 0.2f }, { "amp_s", 0.3f }, { "amp_r", 0.15f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.3f } } },

        { "Bouncing Arp", "Arp", "General", "", {
            { "arp_on", 1 }, { "arp_mode", 2 }, { "arp_rate", 1 }, { "arp_oct", 3 }, { "arp_gate", 0.4f },
            { "a_wave", 2 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", 1 }, { "b_level", 0.4f },
            { "f_cutoff", 2500 }, { "f_reso", 0.25f }, { "f_envamt", 0.3f },
            { "amp_d", 0.25f }, { "amp_s", 0.2f }, { "amp_r", 0.2f },
            { "dly_mix", 0.35f }, { "rev_mix", 0.3f } } },

        { "Random Sparkle", "Arp", "General", "", {
            { "arp_on", 1 }, { "arp_mode", 3 }, { "arp_rate", 3 }, { "arp_oct", 3 }, { "arp_gate", 0.3f },
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 3 }, { "b_oct", 2 }, { "b_level", 0.3f },
            { "amp_d", 0.3f }, { "amp_s", 0.0f }, { "amp_r", 0.4f },
            { "dly_mix", 0.4f }, { "rev_mix", 0.5f } } },

        { "Down Sequence", "Arp", "General", "", {
            { "arp_on", 1 }, { "arp_mode", 1 }, { "arp_rate", 4 }, { "arp_oct", 2 }, { "arp_gate", 0.7f },
            { "a_wave", 1 }, { "a_unison", 3 },
            { "f_cutoff", 1000 }, { "f_reso", 0.5f }, { "f_envamt", 0.45f }, { "fe_d", 0.12f }, { "fe_s", 0.1f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.2f }, { "lfo_amt", 0.4f },
            { "dly_mix", 0.25f } } },

        // ---------------- FX ----------------
        { "Noise Sweep", "FX", "General", "", {
            { "a_wave", 4 },
            { "f_type", 3 }, { "f_cutoff", 1000 }, { "f_reso", 0.6f }, { "f_key", 0.0f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.1f }, { "lfo_amt", 1.0f },
            { "amp_a", 2.0f }, { "amp_s", 1.0f }, { "amp_r", 3.0f },
            { "rev_mix", 0.7f }, { "rev_size", 0.95f } } },

        { "Laser", "FX", "General", "", {
            { "a_wave", 1 },
            { "f_cutoff", 3000 }, { "f_reso", 0.7f },
            { "lfo_dest", 2 }, { "lfo_rate", 8.0f }, { "lfo_amt", 1.0f },
            { "amp_d", 0.4f }, { "amp_s", 0.0f }, { "amp_r", 0.3f },
            { "dly_mix", 0.4f }, { "rev_mix", 0.4f } } },

#include "PresetsGenre.inc"
    };

    return presets;
}

juce::StringArray getPresetCategories()
{
    juce::StringArray cats;
    for (auto& p : getFactoryPresets())
        cats.addIfNotAlreadyThere (p.category);
    return cats;
}


juce::StringArray getPresetStyles()
{
    return { "House", "Tech House", "Dance", "General" };
}

