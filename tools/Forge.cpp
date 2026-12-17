// NovaForge: builds Nova Synth's FREE factory sample instruments.
//  - Pianos from the Salamander Grand Piano V3 (Alexander Holm, CC-BY 3.0).
//  - Keys, organs and voices are synthesised here, so they belong to the project.
//
// Usage: NovaForge <outDir> [salamanderDir]
// Output: <outDir>/<Category>/<Name>/NNN.flac + zones.txt  (same format as NovaImporter)
//         zones.txt line: file|rootNote|lowKey|highKey|pitched(1/0)

#include <juce_audio_formats/juce_audio_formats.h>
#include <regex>
#include <random>

using namespace juce;

static constexpr double SR = 44100.0;
static constexpr double TWO_PI = MathConstants<double>::twoPi;

static double mtof (double m) { return 440.0 * std::pow (2.0, (m - 69.0) / 12.0); }

//==============================================================================
// Small DSP helpers

struct Biquad
{
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;

    void bandpass (double f, double q)    { set (f, q, 0); }
    void lowpass (double f, double q)     { set (f, q, 1); }
    void highpass (double f, double q)    { set (f, q, 2); }

    void set (double f, double q, int type)
    {
        f = jlimit (10.0, SR * 0.45, f);
        const double w = TWO_PI * f / SR, c = std::cos (w), s = std::sin (w), al = s / (2 * q);
        double B0, B1, B2;
        if (type == 0)      { B0 = al;  B1 = 0;     B2 = -al; }
        else if (type == 1) { B0 = (1 - c) / 2; B1 = 1 - c; B2 = (1 - c) / 2; }
        else                { B0 = (1 + c) / 2; B1 = -(1 + c); B2 = (1 + c) / 2; }
        const double A0 = 1 + al;
        b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = -2 * c / A0; a2 = (1 - al) / A0;
    }

    double process (double x)
    {
        const double y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
};

struct Zone { int root; AudioBuffer<float> audio; double sampleRate = SR; };

static void fadeOut (AudioBuffer<float>& b, double seconds)
{
    const int n = jmin (b.getNumSamples(), (int) (seconds * SR));
    b.applyGainRamp (b.getNumSamples() - n, n, 1.0f, 0.0f);
}

static bool writeFlac (const File& f, const AudioBuffer<float>& b, double sr)
{
    f.deleteFile();
    FlacAudioFormat flac;
    std::unique_ptr<OutputStream> os (f.createOutputStream());
    if (os == nullptr) return false;
    std::unique_ptr<AudioFormatWriter> w (flac.createWriterFor (os.get(), sr, 2, 16, {}, 5));
    if (w == nullptr) return false;
    os.release();
    return w->writeFromAudioSampleBuffer (b, 0, b.getNumSamples());
}

static void writeInstrument (const File& root, const String& cat, const String& name, std::vector<Zone>& zones)
{
    const File dir = root.getChildFile (cat).getChildFile (name);
    dir.deleteRecursively();
    dir.createDirectory();

    float peak = 0.0f;
    for (auto& z : zones) peak = jmax (peak, z.audio.getMagnitude (0, z.audio.getNumSamples()));
    // Same loudness for every instrument: middle zone's first second at about -16 dBFS RMS,
    // never above -1 dBFS peak.
    const auto& mid = zones[zones.size() / 2].audio;
    const int win = jmin (mid.getNumSamples(), (int) SR);
    const float rms = 0.5f * (mid.getRMSLevel (0, 0, win) + mid.getRMSLevel (1, 0, win));
    float gain = peak > 0 ? 0.89f / peak : 1.0f;
    if (rms > 0) gain = jmin (gain, 0.158f / rms);

    StringArray lines;
    for (size_t i = 0; i < zones.size(); ++i)
    {
        auto& z = zones[i];
        z.audio.applyGain (gain);
        const int lo = i == 0 ? 0 : (zones[i - 1].root + z.root) / 2 + 1;
        const int hi = i + 1 == zones.size() ? 127 : (z.root + zones[i + 1].root) / 2;
        const String fname = String (z.root).paddedLeft ('0', 3) + ".flac";
        writeFlac (dir.getChildFile (fname), z.audio, z.sampleRate);
        lines.add (fname + "|" + String (z.root) + "|" + String (lo) + "|" + String (hi) + "|1");
    }
    dir.getChildFile ("zones.txt").replaceWithText (lines.joinIntoString ("\n"));
    std::cout << cat << "/" << name << " -> " << zones.size() << " zonas\n";
}

// Renders one instrument: fn (note, L, R, numSamples) fills the buffers.
template <typename Fn>
static void render (const File& out, const String& cat, const String& name, double seconds, Fn fn)
{
    std::vector<Zone> zones;
    for (int note = 30; note <= 96; note += 6)
    {
        Zone z;
        z.root = note;
        z.audio.setSize (2, (int) (seconds * SR));
        z.audio.clear();
        fn (note, z.audio.getWritePointer (0), z.audio.getWritePointer (1), z.audio.getNumSamples());
        // even loudness across the keyboard (formant resonances otherwise favour some notes)
        const int win = jmin (z.audio.getNumSamples(), (int) SR);
        const float rms = 0.5f * (z.audio.getRMSLevel (0, 0, win) + z.audio.getRMSLevel (1, 0, win));
        if (rms > 1.0e-6f) z.audio.applyGain (0.1f / rms);
        fadeOut (z.audio, 0.08);
        zones.push_back (std::move (z));
    }
    writeInstrument (out, cat, name, zones);
}

//==============================================================================
// Electric pianos (FM)

struct EPianoSpec
{
    double modRatio, index, indexDecay;     // body
    double tineRatio, tineIndex, tineDecay; // attack "tine"
    double decayLow, decayHigh;             // amp decay time (s) at low / high notes
    double drive, asym, tremRate, tremDepth, panDepth;
};

static void epiano (const EPianoSpec& s, int note, float* L, float* R, int n)
{
    const double f = mtof (note);
    const double t60 = jmap ((double) jlimit (30, 96, note), 30.0, 96.0, s.decayLow, s.decayHigh);
    double pc = 0, pm = 0, pt = 0;
    const double keyBright = jmap ((double) note, 30.0, 96.0, 1.2, 0.6);
    for (int i = 0; i < n; ++i)
    {
        const double t = i / SR;
        const double amp = std::exp (-6.9 * t / t60) * (1.0 - std::exp (-t / 0.0015));
        const double idx = keyBright * (s.index * std::exp (-t / s.indexDecay) + 0.25 * s.index);
        const double tine = s.tineIndex * std::exp (-t / s.tineDecay);
        const double mod = std::sin (pm) * idx + std::sin (pt) * tine;
        double x = std::sin (pc + mod);
        x = (std::tanh (s.drive * x + s.asym) - std::tanh (s.asym)) / std::tanh (s.drive);
        const double trem = 1.0 - s.tremDepth * (0.5 + 0.5 * std::sin (TWO_PI * s.tremRate * t));
        const double pan = s.panDepth * std::sin (TWO_PI * s.tremRate * t);
        const double y = x * amp * trem;
        L[i] = (float) (y * (1.0 - pan));
        R[i] = (float) (y * (1.0 + pan));
        pc += TWO_PI * f / SR;
        pm += TWO_PI * f * s.modRatio / SR;
        pt += TWO_PI * f * s.tineRatio / SR;
    }
}

//==============================================================================
// Drawbar organ (additive) with percussion, key click, drive and a simple Leslie

struct OrganSpec
{
    std::vector<std::pair<double, double>> bars; // harmonic ratio, level
    double percRatio, percLevel, percDecay;
    double click, drive, leslieRate, leslieDepth;
};

static void organ (const OrganSpec& s, int note, float* L, float* R, int n, std::mt19937& rng)
{
    const double f = mtof (note);
    std::vector<double> ph (s.bars.size(), 0.0);
    double pp = 0;
    std::uniform_real_distribution<double> noise (-1.0, 1.0);
    Biquad clickF; clickF.bandpass (2500, 1.2);
    for (int i = 0; i < n; ++i)
    {
        const double t = i / SR;
        double x = 0;
        for (size_t k = 0; k < s.bars.size(); ++k)
        {
            const double fk = f * s.bars[k].first;
            if (fk < SR * 0.45) x += s.bars[k].second * std::sin (ph[k]);
            ph[k] += TWO_PI * fk / SR;
        }
        x += s.percLevel * std::exp (-t / s.percDecay) * std::sin (pp);
        pp += TWO_PI * f * s.percRatio / SR;
        x += s.click * std::exp (-t / 0.004) * clickF.process (noise (rng));
        x *= 1.0 - std::exp (-t / 0.004);
        x = std::tanh (s.drive * x) / std::tanh (s.drive);
        const double lfo = std::sin (TWO_PI * s.leslieRate * t);
        L[i] = (float) (x * (1.0 - s.leslieDepth * lfo));
        R[i] = (float) (x * (1.0 + s.leslieDepth * lfo));
    }
}

//==============================================================================
// Voices: band-limited glottal source + parallel formant filters

struct Vowel { double f1, f2, f3, f4; };
static const Vowel vA { 800, 1150, 2900, 3900 }, vO { 450, 800, 2830, 3800 },
                   vU { 325, 700, 2530, 3500 }, vE { 400, 1600, 2700, 3300 },
                   vI { 300, 2200, 3000, 3700 }, vM { 250, 1100, 2400, 3300 };

static Vowel mix (const Vowel& a, const Vowel& b, double k)
{
    return { a.f1 + (b.f1 - a.f1) * k, a.f2 + (b.f2 - a.f2) * k, a.f3 + (b.f3 - a.f3) * k, a.f4 + (b.f4 - a.f4) * k };
}

struct VoiceSpec
{
    int voices;            // unison singers
    double detuneCents;    // spread
    double attack;         // s
    double vibRate, vibDepth, vibDelay; // Hz, semitones, s
    double breath;         // noise amount
    double tilt;           // spectral slope of the source (higher = darker)
    double lowpass;        // final lowpass Hz
    double formantQ;
    double octave;         // played pitch offset in semitones (for "unreal" sounds)
    std::function<Vowel (double t)> vowel;
};

static void voice (const VoiceSpec& s, int note, float* L, float* R, int n, std::mt19937& rng)
{
    std::uniform_real_distribution<double> uni (-1.0, 1.0);
    std::vector<double> outL ((size_t) n, 0.0), outR ((size_t) n, 0.0);

    for (int v = 0; v < s.voices; ++v)
    {
        const double det = s.voices == 1 ? 0.0 : s.detuneCents * (2.0 * v / (s.voices - 1) - 1.0) / 100.0;
        const double pan = s.voices == 1 ? 0.0 : 0.8 * (2.0 * v / (s.voices - 1) - 1.0);
        const double vibPhase0 = TWO_PI * (v * 0.37);
        const double rateJitter = 1.0 + 0.08 * uni (rng);
        double phase = TWO_PI * std::abs (uni (rng));
        Biquad fm[4];
        Biquad lp; lp.lowpass (s.lowpass, 0.707);
        double drift = 0;

        for (int i = 0; i < n; ++i)
        {
            const double t = i / SR;
            if ((i & 63) == 0)
            {
                const Vowel w = s.vowel (t);
                fm[0].bandpass (w.f1, s.formantQ);
                fm[1].bandpass (w.f2, s.formantQ * 1.3);
                fm[2].bandpass (w.f3, s.formantQ * 1.8);
                fm[3].bandpass (w.f4, s.formantQ * 2.2);
                drift = 0.98 * drift + 0.02 * uni (rng) * 0.05;
            }
            const double vibAmt = s.vibDepth * jlimit (0.0, 1.0, (t - s.vibDelay) / 0.6);
            const double vib = vibAmt * std::sin (TWO_PI * s.vibRate * rateJitter * t + vibPhase0);
            const double f0 = mtof (note + s.octave + det + vib + drift);

            // band-limited source with ~-(6*tilt) dB/oct slope
            double src = 0;
            const int maxH = jmin (60, (int) (8000.0 / f0));
            for (int h = 1; h <= maxH; ++h)
                src += std::sin (phase * h) / std::pow ((double) h, s.tilt);
            phase += TWO_PI * f0 / SR;
            if (phase > TWO_PI * 1000) phase -= TWO_PI * 1000;
            src += s.breath * uni (rng);

            double y = fm[0].process (src) * 1.0 + fm[1].process (src) * 0.6
                     + fm[2].process (src) * 0.3 + fm[3].process (src) * 0.15;
            y = lp.process (y);
            const double env = 1.0 - std::exp (-t / s.attack);
            outL[(size_t) i] += y * env * (1.0 - pan);
            outR[(size_t) i] += y * env * (1.0 + pan);
        }
    }
    for (int i = 0; i < n; ++i) { L[i] = (float) outL[(size_t) i]; R[i] = (float) outR[(size_t) i]; }
}

//==============================================================================
// Pianos from Salamander

static AudioFormatManager formats;

static bool loadStereo (const File& f, AudioBuffer<float>& out, double& sr)
{
    std::unique_ptr<AudioFormatReader> r (formats.createReaderFor (f));
    if (r == nullptr) return false;
    const int len = (int) r->lengthInSamples;
    AudioBuffer<float> tmp ((int) jmax (1u, r->numChannels), len);
    r->read (&tmp, 0, len, 0, true, true);
    out.setSize (2, len);
    out.copyFrom (0, 0, tmp, 0, 0, len);
    out.copyFrom (1, 0, tmp, tmp.getNumChannels() > 1 ? 1 : 0, 0, len);
    sr = r->sampleRate;
    return true;
}

static std::vector<Zone> loadSalamander (const File& dir, int velocity, double seconds)
{
    std::vector<Zone> zones;
    static const std::regex re ("^([A-G])(#?)(\\d)v(\\d+)\\.wav$", std::regex::icase);
    for (auto& f : dir.findChildFiles (File::findFiles, true, "*.wav"))
    {
        const std::string fn = f.getFileName().toStdString();
        std::smatch m;
        if (! std::regex_match (fn, m, re) || std::stoi (m[4].str()) != velocity) continue;
        static const int pcs[] = { 9, 11, 0, 2, 4, 5, 7 };
        const int note = 12 * (std::stoi (m[3].str()) + 1) + pcs[std::toupper (m[1].str()[0]) - 'A'] + (m[2].length() ? 1 : 0);
        if (note % 6 != 0) continue; // keep C and F# only: one zone every half octave
        Zone z; z.root = note;
        if (! loadStereo (f, z.audio, z.sampleRate)) continue;
        const int len = jmin (z.audio.getNumSamples(), (int) (seconds * z.sampleRate));
        z.audio.setSize (2, len, true);
        const int fade = (int) (0.08 * z.sampleRate);
        z.audio.applyGainRamp (len - fade, fade, 1.0f, 0.0f);
        zones.push_back (std::move (z));
    }
    std::sort (zones.begin(), zones.end(), [] (const Zone& a, const Zone& b) { return a.root < b.root; });
    return zones;
}

// Old record: band-limited, a bit of wow, saturation and crackle.
static void vinylise (AudioBuffer<float>& b, double sr, std::mt19937& rng)
{
    std::uniform_real_distribution<double> uni (0.0, 1.0);
    const int n = b.getNumSamples();
    AudioBuffer<float> src (b);
    for (int ch = 0; ch < 2; ++ch)
    {
        Biquad hp, lp; hp.highpass (140, 0.7); lp.lowpass (5500, 0.7);
        const float* in = src.getReadPointer (ch);
        float* out = b.getWritePointer (ch);
        for (int i = 0; i < n; ++i)
        {
            const double t = i / sr;
            const double d = 0.0012 * sr * (1.0 + std::sin (TWO_PI * 0.55 * t)); // wow, up to ~2.4 ms
            const double pos = jmax (0.0, i - d);
            const int k = (int) pos; const double fr = pos - k;
            double x = in[k] + fr * ((k + 1 < n ? in[k + 1] : in[k]) - in[k]);
            x = std::tanh (1.6 * lp.process (hp.process (x)));
            if (uni (rng) < 0.0004) x += 0.08 * (uni (rng) - 0.5); // crackle
            out[i] = (float) x;
        }
    }
}

// Broken upright: two slightly out-of-tune strings, darker, lightly crushed.
static void breakPiano (AudioBuffer<float>& b, double sr)
{
    const int n = b.getNumSamples();
    AudioBuffer<float> src (b);
    const double ratio = std::pow (2.0, 18.0 / 1200.0);
    for (int ch = 0; ch < 2; ++ch)
    {
        Biquad lp; lp.lowpass (3800, 0.8);
        const float* in = src.getReadPointer (ch);
        float* out = b.getWritePointer (ch);
        for (int i = 0; i < n; ++i)
        {
            const double pos = i * ratio;
            const int k = (int) pos; const double fr = pos - k;
            const double sharp = k + 1 < n ? in[k] + fr * (in[k + 1] - in[k]) : 0.0;
            double x = 0.6 * in[i] + 0.45 * sharp;
            x = std::round (x * 512.0) / 512.0;
            out[i] = (float) lp.process (x);
        }
    }
    (void) sr;
}

//==============================================================================

int main (int argc, char** argv)
{
    formats.registerBasicFormats();
    if (argc < 2) { std::cout << "Uso: NovaForge <carpetaSalida> [carpetaSalamander]\n"; return 1; }
    const File out { String (argv[1]) };
    out.createDirectory();
    std::mt19937 rng (1234);

    // ---------------- Pianos (Salamander, CC-BY 3.0) ----------------
    if (argc > 2)
    {
        const File sal { String (argv[2]) };
        auto grand = loadSalamander (sal, 11, 6.0);
        if (grand.empty()) std::cout << "No encuentro los WAV del Salamander en " << sal.getFullPathName() << "\n";
        else
        {
            auto vinyl = loadSalamander (sal, 9, 6.0);
            auto broken = loadSalamander (sal, 8, 6.0);
            for (auto& z : vinyl) vinylise (z.audio, z.sampleRate, rng);
            for (auto& z : broken) breakPiano (z.audio, z.sampleRate);
            writeInstrument (out, "Piano", "Concert Grand", grand);
            writeInstrument (out, "Piano", "Vinyl Grand", vinyl);
            writeInstrument (out, "Piano", "Broken Piano", broken);
        }
    }

    // ---------------- Keys ----------------
    render (out, "Keys", "Electric Piano", 5.0, [] (int note, float* L, float* R, int n)
    {   // tine piano: soft body, bell-like attack, stereo tremolo
        epiano ({ 1.0, 1.6, 0.6, 14.0, 1.2, 0.018, 4.5, 1.6, 1.25, 0.15, 4.8, 0.0, 0.35 }, note, L, R, n);
    });
    render (out, "Keys", "Wurlitzer", 4.0, [] (int note, float* L, float* R, int n)
    {   // reed piano: odd harmonics from asymmetric drive, amplitude tremolo
        epiano ({ 1.0, 1.3, 0.35, 7.0, 0.5, 0.01, 3.2, 1.1, 2.2, 0.35, 5.6, 0.18, 0.05 }, note, L, R, n);
    });
    render (out, "Keys", "FM Keys", 4.0, [] (int note, float* L, float* R, int n)
    {   // glassy DX-style keys
        epiano ({ 2.0, 2.6, 0.45, 9.0, 0.9, 0.025, 3.6, 1.3, 1.1, 0.0, 0.0, 0.0, 0.0 }, note, L, R, n);
    });

    // ---------------- Organs ----------------
    render (out, "Organ", "House Organ", 4.0, [&rng] (int note, float* L, float* R, int n)
    {   // bright, punchy 90s house organ: 16' 8' 5 1/3' 4' 2' full, 2nd-harmonic percussion, crunch
        organ ({ { { 0.5, 0.8 }, { 1, 1.0 }, { 1.5, 0.8 }, { 2, 0.6 }, { 3, 0.25 }, { 4, 0.4 }, { 6, 0.15 }, { 8, 0.12 } },
                 2.0, 0.6, 0.25, 0.25, 2.2, 0.8, 0.04 }, note, L, R, n, rng);
    });
    render (out, "Organ", "Chill Organ", 4.0, [&rng] (int note, float* L, float* R, int n)
    {   // soft, flutey organ with slow Leslie
        organ ({ { { 1, 1.0 }, { 2, 0.35 }, { 4, 0.12 } }, 3.0, 0.0, 0.3, 0.05, 1.0, 0.7, 0.12 }, note, L, R, n, rng);
    });
    render (out, "Organ", "Tone Organ", 4.0, [&rng] (int note, float* L, float* R, int n)
    {   // hollow tonewheel: 8' + 2 2/3' + 2', 3rd-harmonic percussion
        organ ({ { { 1, 1.0 }, { 3, 0.6 }, { 4, 0.45 }, { 5, 0.15 } }, 3.0, 0.7, 0.2, 0.15, 1.5, 6.2, 0.08 }, note, L, R, n, rng);
    });

    // ---------------- Voices ----------------
    render (out, "Vocal", "Vocal Hum", 5.0, [&rng] (int note, float* L, float* R, int n)
    {
        voice ({ 1, 0, 0.09, 5.2, 0.25, 0.35, 0.01, 1.6, 2200, 1.5, 0, [] (double) { return vM; } }, note, L, R, n, rng);
    });
    render (out, "Vocal", "Formant Choir", 5.0, [&rng] (int note, float* L, float* R, int n)
    {
        voice ({ 6, 14, 0.25, 5.0, 0.18, 0.3, 0.03, 1.0, 7000, 7, 0, [] (double) { return vA; } }, note, L, R, n, rng);
    });
    render (out, "Vocal", "Dark Choir", 5.0, [&rng] (int note, float* L, float* R, int n)
    {
        voice ({ 8, 18, 0.45, 4.6, 0.15, 0.4, 0.02, 1.3, 3200, 6, 0, [] (double) { return vU; } }, note, L, R, n, rng);
    });
    render (out, "Vocal", "Vocal Tract", 5.0, [&rng] (int note, float* L, float* R, int n)
    {   // one voice gliding through vowels: a -> e -> i -> o
        voice ({ 1, 0, 0.06, 5.4, 0.3, 0.5, 0.015, 0.9, 8000, 4.5, 0, [] (double t)
        {
            const double k = std::fmod (t / 1.2, 4.0);
            const Vowel seq[] = { vA, vE, vI, vO, vA };
            const int a = (int) k;
            return mix (seq[a], seq[a + 1], k - a);
        } }, note, L, R, n, rng);
    });
    render (out, "Vocal", "Unreal Vox", 5.0, [&rng] (int note, float* L, float* R, int n)
    {   // synthetic "ee" with fast vibrato and tight formants
        voice ({ 3, 9, 0.03, 7.5, 0.4, 0.15, 0.0, 0.7, 9000, 5, 0, [] (double t)
        {
            return mix (vI, vE, 0.5 + 0.5 * std::sin (TWO_PI * 0.4 * t));
        } }, note, L, R, n, rng);
    });

    out.getChildFile ("LICENCIA-SAMPLES.txt").replaceWithText (
        "Samples de fábrica de Nova Synth\n"
        "================================\n\n"
        "Piano/Concert Grand, Piano/Vinyl Grand y Piano/Broken Piano están hechos a partir del\n"
        "Salamander Grand Piano V3, de Alexander Holm, con licencia Creative Commons\n"
        "Reconocimiento 3.0 (CC-BY 3.0): https://creativecommons.org/licenses/by/3.0/\n"
        "Vinyl Grand y Broken Piano son versiones procesadas (filtro, saturación, desafinación).\n\n"
        "Keys, Organ y Vocal están sintetizados por el propio Nova Synth (herramienta NovaForge)\n"
        "y se distribuyen con la misma licencia que el programa.\n");
    return 0;
}
