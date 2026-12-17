// Genre presets (included inside the factory preset list in Presets.cpp).
// Sample ids refer to folders in Documents/Nova Synth/Samples.

        // ====================== HOUSE ======================
        { "Classic House Piano", "Piano", "House", "Piano/Concert Grand", {
            { "a_on", 0 }, { "s_on", 1 }, { "s_level", 0.9f },
            { "f_cutoff", 16000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.4f },
            { "cho_mix", 0.15f }, { "rev_mix", 0.25f } } },

        { "Vinyl House Keys", "Piano", "House", "Piano/Vinyl Grand", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 6000 }, { "f_key", 0.2f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.35f },
            { "cho_mix", 0.2f }, { "rev_mix", 0.25f } } },

        { "Lo-Fi Broken Piano", "Piano", "House", "Piano/Broken Piano", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 4000 }, { "f_key", 0.2f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.5f },
            { "rev_mix", 0.35f }, { "m_move", 0.2f } } },

        { "Piano Stab House", "Stab", "House", "Piano/Concert Grand", {
            { "s_on", 1 }, { "s_level", 0.85f },
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 18 }, { "a_level", 0.35f },
            { "f_cutoff", 5000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.8f }, { "amp_s", 0.0f }, { "amp_r", 0.3f },
            { "rev_mix", 0.3f }, { "dly_mix", 0.15f } } },

        { "Deep Rhodes", "Keys", "House", "Keys/Electric Piano", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 9000 }, { "f_key", 0.0f },
            { "amp_a", 0.002f }, { "amp_s", 1.0f }, { "amp_r", 0.45f },
            { "lfo_dest", 3 }, { "lfo_rate", 4.5f }, { "lfo_amt", 0.15f },
            { "cho_mix", 0.35f }, { "rev_mix", 0.3f } } },

        { "Wurli Groove", "Keys", "House", "Keys/Wurlitzer", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 12000 }, { "f_key", 0.0f },
            { "amp_a", 0.002f }, { "amp_s", 1.0f }, { "amp_r", 0.3f },
            { "cho_mix", 0.25f }, { "dly_mix", 0.15f }, { "rev_mix", 0.2f } } },

        { "90s Organ Bass", "Organ", "House", "Organ/House Organ", {
            { "a_on", 0 }, { "s_on", 1 }, { "s_oct", -1 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", -1 }, { "b_level", 0.35f },
            { "f_cutoff", 3000 }, { "f_reso", 0.2f }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.12f },
            { "rev_mix", 0.0f } } },

        { "Gospel Organ", "Organ", "House", "Organ/Chill Organ", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 10000 }, { "f_key", 0.0f },
            { "amp_a", 0.01f }, { "amp_s", 1.0f }, { "amp_r", 0.25f },
            { "cho_mix", 0.4f }, { "rev_mix", 0.3f } } },

        { "Deep House Chords", "Stab", "House", "", {
            { "a_wave", 1 }, { "a_unison", 3 }, { "a_detune", 12 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_level", 0.5f },
            { "f_cutoff", 900 }, { "f_reso", 0.25f }, { "f_envamt", 0.35f }, { "fe_d", 0.35f }, { "fe_s", 0.1f },
            { "amp_d", 0.6f }, { "amp_s", 0.25f }, { "amp_r", 0.3f },
            { "cho_mix", 0.3f }, { "dly_mix", 0.2f }, { "rev_mix", 0.35f } } },

        { "Pumping Strings", "Pad", "House", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 20 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 3 }, { "b_level", 0.4f },
            { "f_cutoff", 2500 }, { "f_reso", 0.15f },
            { "amp_a", 0.3f }, { "amp_s", 1.0f }, { "amp_r", 0.8f },
            { "rev_mix", 0.4f }, { "m_pump", 0.7f } } },

        { "Soulful Choir", "Vocal", "House", "Vocal/Formant Choir", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 12000 }, { "f_key", 0.0f },
            { "amp_a", 0.25f }, { "amp_s", 1.0f }, { "amp_r", 1.2f },
            { "cho_mix", 0.3f }, { "rev_mix", 0.5f } } },

        { "Vocal Hum Pad", "Vocal", "House", "Vocal/Vocal Hum", {
            { "s_on", 1 },
            { "a_wave", 3 }, { "a_unison", 3 }, { "a_detune", 10 }, { "a_level", 0.2f },
            { "f_cutoff", 6000 }, { "f_key", 0.0f },
            { "amp_a", 0.4f }, { "amp_s", 1.0f }, { "amp_r", 1.5f },
            { "rev_mix", 0.4f }, { "m_space", 0.3f } } },

        { "Vox - Dance With Me", "Vocal", "House", "Vocal Phrases/Dance With Me", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.3f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.2f } } },

        { "Vox - Peace Love Energy", "Vocal", "House", "Vocal Phrases/Peace Love Energy", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.3f },
            { "dly_mix", 0.15f }, { "rev_mix", 0.25f } } },

        { "Vox - Life Is A Miracle", "Vocal", "House", "Vocal Phrases/Life Is A Miracle", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.3f },
            { "rev_mix", 0.25f } } },

        { "House Bass Pluck", "Bass", "House", "", {
            { "a_wave", 1 }, { "a_oct", -1 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", -1 }, { "b_level", 0.5f },
            { "f_cutoff", 500 }, { "f_reso", 0.3f }, { "f_envamt", 0.45f }, { "f_key", 0.0f },
            { "fe_a", 0.001f }, { "fe_d", 0.15f }, { "fe_s", 0.1f },
            { "amp_d", 0.3f }, { "amp_s", 0.5f }, { "amp_r", 0.08f },
            { "rev_mix", 0.0f } } },

        // ====================== TECH HOUSE ======================
        { "Rolling Bass", "Bass", "Tech House", "", {
            { "a_wave", 1 }, { "a_oct", -1 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", -1 }, { "b_level", 0.4f },
            { "f_cutoff", 220 }, { "f_reso", 0.35f }, { "f_envamt", 0.55f }, { "f_key", 0.0f },
            { "fe_a", 0.001f }, { "fe_d", 0.14f }, { "fe_s", 0.05f },
            { "amp_a", 0.001f }, { "amp_d", 0.25f }, { "amp_s", 0.4f }, { "amp_r", 0.06f },
            { "rev_mix", 0.0f } } },

        { "Rubber Bass", "Bass", "Tech House", "", {
            { "a_wave", 2 }, { "a_oct", -1 },
            { "f_cutoff", 160 }, { "f_reso", 0.55f }, { "f_envamt", 0.6f }, { "f_key", 0.0f },
            { "fe_a", 0.001f }, { "fe_d", 0.1f }, { "fe_s", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.2f }, { "amp_s", 0.3f }, { "amp_r", 0.05f },
            { "rev_mix", 0.0f } } },

        { "Sub Pluck Bass", "Bass", "Tech House", "", {
            { "a_wave", 0 }, { "a_oct", -1 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_level", 0.3f },
            { "f_cutoff", 400 }, { "f_envamt", 0.4f }, { "f_key", 0.0f }, { "fe_d", 0.08f }, { "fe_s", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.18f }, { "amp_s", 0.3f }, { "amp_r", 0.05f },
            { "rev_mix", 0.0f } } },

        { "Acid 303 Line", "Bass", "Tech House", "", {
            { "a_wave", 1 }, { "a_oct", -1 },
            { "f_cutoff", 280 }, { "f_reso", 0.82f }, { "f_envamt", 0.7f }, { "fe_d", 0.18f }, { "fe_s", 0.05f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.04f },
            { "dly_mix", 0.15f }, { "dly_time", 0 }, { "rev_mix", 0.0f } } },

        { "Minimal Bleep", "Pluck", "Tech House", "", {
            { "a_wave", 0 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.15f },
            { "f_cutoff", 12000 },
            { "amp_a", 0.001f }, { "amp_d", 0.12f }, { "amp_s", 0.0f }, { "amp_r", 0.08f },
            { "dly_mix", 0.3f }, { "dly_fb", 0.45f }, { "rev_mix", 0.2f } } },

        { "Tech Stab", "Stab", "Tech House", "", {
            { "a_wave", 1 }, { "a_unison", 3 }, { "a_detune", 10 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_semi", 7 }, { "b_level", 0.6f },
            { "f_type", 3 }, { "f_cutoff", 1400 }, { "f_reso", 0.45f }, { "f_envamt", 0.3f }, { "fe_d", 0.1f }, { "fe_s", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.18f }, { "amp_s", 0.0f }, { "amp_r", 0.12f },
            { "dly_mix", 0.3f }, { "dly_fb", 0.5f }, { "rev_mix", 0.3f } } },

        { "Dub Chord", "Stab", "Tech House", "", {
            { "a_wave", 1 }, { "a_unison", 3 }, { "a_detune", 8 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_level", 0.5f },
            { "f_cutoff", 600 }, { "f_reso", 0.3f }, { "f_envamt", 0.4f }, { "fe_d", 0.15f }, { "fe_s", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.3f }, { "amp_s", 0.0f }, { "amp_r", 0.2f },
            { "dly_mix", 0.45f }, { "dly_time", 4 }, { "dly_fb", 0.65f }, { "rev_mix", 0.35f } } },

        { "Tech Perc Hit", "FX", "Tech House", "", {
            { "a_wave", 4 },
            { "b_on", 1 }, { "b_wave", 0 }, { "b_oct", 1 }, { "b_level", 0.5f },
            { "f_type", 3 }, { "f_cutoff", 3000 }, { "f_reso", 0.5f }, { "f_key", 0.8f },
            { "amp_a", 0.001f }, { "amp_d", 0.06f }, { "amp_s", 0.0f }, { "amp_r", 0.05f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.15f } } },

        { "Tech Organ Stab", "Organ", "Tech House", "Organ/House Organ", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 5000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_d", 0.25f }, { "amp_s", 0.0f }, { "amp_r", 0.15f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.2f } } },

        { "Hypnotic Arp", "Arp", "Tech House", "", {
            { "arp_on", 1 }, { "arp_mode", 0 }, { "arp_rate", 3 }, { "arp_oct", 1 }, { "arp_gate", 0.3f },
            { "a_wave", 1 },
            { "f_cutoff", 700 }, { "f_reso", 0.6f }, { "f_envamt", 0.45f }, { "fe_d", 0.1f }, { "fe_s", 0.0f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.1f }, { "lfo_amt", 0.5f },
            { "amp_d", 0.2f }, { "amp_s", 0.2f }, { "amp_r", 0.1f },
            { "dly_mix", 0.3f } } },

        { "Dark Vocal Tract", "Vocal", "Tech House", "Vocal/Vocal Tract", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 2000 }, { "f_reso", 0.3f }, { "f_key", 0.0f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.3f }, { "lfo_amt", 0.2f },
            { "amp_a", 0.05f }, { "amp_s", 1.0f }, { "amp_r", 0.6f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.4f } } },

        { "Vox - Turn Out The Lights", "Vocal", "Tech House", "Vocal Phrases/Turn Out The Lights", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.2f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.15f } } },

        { "Vox - Pa Pa Pam", "Vocal", "Tech House", "Vocal Phrases/Pa Pa Pam", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.2f },
            { "rev_mix", 0.15f } } },

        { "Vox - Never Too Late", "Vocal", "Tech House", "Vocal Phrases/Never Too Late", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.2f },
            { "rev_mix", 0.15f } } },

        { "Vox Chop Kit", "Vocal", "Tech House", "Vocal/Chop Kit", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.15f },
            { "dly_mix", 0.2f }, { "rev_mix", 0.2f } } },

        // ====================== DANCE ======================
        { "Festival Supersaw", "Lead", "Dance", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 32 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 7 }, { "b_detune", 28 }, { "b_level", 0.45f },
            { "f_cutoff", 9000 },
            { "amp_a", 0.003f }, { "amp_s", 1.0f }, { "amp_r", 0.35f },
            { "cho_mix", 0.2f }, { "dly_mix", 0.2f }, { "rev_mix", 0.35f }, { "m_pump", 0.4f } } },

        { "Dance Piano", "Piano", "Dance", "Piano/Concert Grand", {
            { "a_on", 0 }, { "s_on", 1 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.12f },
            { "f_cutoff", 16000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.35f },
            { "rev_mix", 0.3f }, { "m_pump", 0.5f } } },

        { "Euro Lead", "Lead", "Dance", "", {
            { "a_wave", 1 }, { "a_unison", 3 }, { "a_detune", 15 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.4f },
            { "f_cutoff", 5000 }, { "f_reso", 0.2f },
            { "lfo_dest", 2 }, { "lfo_rate", 5.5f }, { "lfo_amt", 0.015f },
            { "amp_s", 1.0f }, { "amp_r", 0.25f },
            { "dly_mix", 0.25f }, { "rev_mix", 0.25f } } },

        { "Pumping Pad", "Pad", "Dance", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 30 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 5 }, { "b_detune", 25 }, { "b_level", 0.5f },
            { "f_cutoff", 4000 }, { "f_reso", 0.15f },
            { "amp_a", 0.2f }, { "amp_s", 1.0f }, { "amp_r", 1.0f },
            { "cho_mix", 0.3f }, { "rev_mix", 0.45f }, { "m_pump", 0.85f } } },

        { "Offbeat Bass", "Bass", "Dance", "", {
            { "a_wave", 1 }, { "a_oct", -1 }, { "a_unison", 3 }, { "a_detune", 10 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", -1 }, { "b_level", 0.5f },
            { "f_cutoff", 900 }, { "f_reso", 0.2f }, { "f_envamt", 0.35f }, { "f_key", 0.0f }, { "fe_d", 0.12f }, { "fe_s", 0.1f },
            { "amp_a", 0.001f }, { "amp_d", 0.2f }, { "amp_s", 0.5f }, { "amp_r", 0.05f },
            { "rev_mix", 0.0f } } },

        { "Rave Hoover", "Lead", "Dance", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 60 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", -1 }, { "b_unison", 5 }, { "b_detune", 50 }, { "b_level", 0.6f },
            { "f_cutoff", 3000 }, { "f_reso", 0.2f },
            { "amp_a", 0.02f }, { "amp_s", 1.0f }, { "amp_r", 0.4f },
            { "cho_mix", 0.5f }, { "rev_mix", 0.3f } } },

        { "Dance Pluck", "Pluck", "Dance", "", {
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 28 },
            { "b_on", 1 }, { "b_wave", 1 }, { "b_oct", 1 }, { "b_unison", 5 }, { "b_level", 0.4f },
            { "f_cutoff", 700 }, { "f_reso", 0.2f }, { "f_envamt", 0.7f }, { "fe_d", 0.28f }, { "fe_s", 0.0f },
            { "amp_d", 0.4f }, { "amp_s", 0.0f }, { "amp_r", 0.3f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.3f }, { "m_pump", 0.3f } } },

        { "Uplifting Arp", "Arp", "Dance", "", {
            { "arp_on", 1 }, { "arp_mode", 2 }, { "arp_rate", 3 }, { "arp_oct", 2 }, { "arp_gate", 0.5f },
            { "a_wave", 1 }, { "a_unison", 5 }, { "a_detune", 22 },
            { "b_on", 1 }, { "b_wave", 2 }, { "b_oct", 1 }, { "b_level", 0.3f },
            { "f_cutoff", 1200 }, { "f_reso", 0.25f }, { "f_envamt", 0.5f }, { "fe_d", 0.15f }, { "fe_s", 0.1f },
            { "amp_d", 0.2f }, { "amp_s", 0.3f }, { "amp_r", 0.15f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.3f } } },

        { "White Noise Riser", "FX", "Dance", "", {
            { "a_wave", 4 },
            { "f_type", 2 }, { "f_cutoff", 400 }, { "f_reso", 0.3f }, { "f_key", 0.0f },
            { "lfo_dest", 1 }, { "lfo_rate", 0.05f }, { "lfo_amt", 0.9f },
            { "amp_a", 4.0f }, { "amp_s", 1.0f }, { "amp_r", 2.0f },
            { "rev_mix", 0.5f } } },

        { "Big Room Choir", "Vocal", "Dance", "Vocal/Dark Choir", {
            { "s_on", 1 },
            { "a_wave", 1 }, { "a_unison", 7 }, { "a_detune", 25 }, { "a_level", 0.3f },
            { "f_cutoff", 7000 }, { "f_key", 0.0f },
            { "amp_a", 0.15f }, { "amp_s", 1.0f }, { "amp_r", 1.2f },
            { "rev_mix", 0.45f }, { "m_space", 0.4f } } },

        { "Unreal Vox Lead", "Vocal", "Dance", "Vocal/Unreal Vox", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 14000 }, { "f_key", 0.0f },
            { "amp_a", 0.01f }, { "amp_s", 1.0f }, { "amp_r", 0.4f },
            { "dly_mix", 0.3f }, { "rev_mix", 0.35f } } },

        { "Vox - I Feel Good", "Vocal", "Dance", "Vocal Phrases/I Feel Good", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.3f },
            { "rev_mix", 0.2f } } },

        { "Vox - Oh Oh", "Vocal", "Dance", "Vocal Phrases/Oh Oh Harmony", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 20000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.4f },
            { "rev_mix", 0.25f } } },

        { "FM House Keys", "Keys", "Dance", "Keys/FM Keys", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 14000 }, { "f_key", 0.0f },
            { "amp_a", 0.001f }, { "amp_s", 1.0f }, { "amp_r", 0.35f },
            { "cho_mix", 0.2f }, { "rev_mix", 0.3f } } },

        { "Tone Organ Pump", "Organ", "Dance", "Organ/Tone Organ", {
            { "a_on", 0 }, { "s_on", 1 },
            { "f_cutoff", 12000 }, { "f_key", 0.0f },
            { "amp_a", 0.005f }, { "amp_s", 1.0f }, { "amp_r", 0.2f },
            { "rev_mix", 0.25f }, { "m_pump", 0.4f } } },
