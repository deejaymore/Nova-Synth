// Renders every preset offline (note C3 = MIDI 60, held 1.2 s) and reports level and detected pitch.
#include <juce_audio_processors/juce_audio_processors.h>
#include "../src/PluginProcessor.h"

using namespace juce;

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

static float detectMidi (const float* x, int n, double sr)
{
    const int W = 4096, tauMin = (int) (sr / 2000.0), tauMax = (int) (sr / 30.0);
    if (n < W + tauMax) return -1.0f;
    std::vector<double> d ((size_t) tauMax + 1, 0.0), cm ((size_t) tauMax + 1, 1.0);
    for (int tau = 1; tau <= tauMax; ++tau)
    {
        double s = 0;
        for (int i = 0; i < W; ++i) { const double diff = x[i] - x[i + tau]; s += diff * diff; }
        d[(size_t) tau] = s;
    }
    double run = 0;
    for (int tau = 1; tau <= tauMax; ++tau) { run += d[(size_t) tau]; cm[(size_t) tau] = run > 0 ? d[(size_t) tau] * tau / run : 1.0; }
    for (int tau = tauMin; tau < tauMax; ++tau)
        if (cm[(size_t) tau] < 0.2)
        {
            while (tau + 1 < tauMax && cm[(size_t) tau + 1] < cm[(size_t) tau]) ++tau;
            return (float) (69.0 + 12.0 * std::log2 (sr / tau / 440.0));
        }
    return -1.0f;
}

int main()
{
    ScopedJuceInitialiser_GUI init;
    const double sr = 44100.0;
    const int block = 512;

    std::unique_ptr<AudioProcessor> proc (createPluginFilter());
    proc->setPlayConfigDetails (0, 2, sr, block);
    proc->prepareToPlay (sr, block);

    int problems = 0;
    for (int p = 0; p < proc->getNumPrograms(); ++p)
    {
        proc->setCurrentProgram (p);
        proc->prepareToPlay (sr, block); // resets FX tails between presets

        const int total = (int) (sr * 2.0), noteOffAt = (int) (sr * 1.2);
        AudioBuffer<float> out (2, total);
        AudioBuffer<float> buf (2, block);

        for (int pos = 0; pos < total; pos += block)
        {
            const int n = jmin (block, total - pos);
            buf.setSize (2, n, false, false, true);
            MidiBuffer midi;
            if (pos == 0) midi.addEvent (MidiMessage::noteOn (1, 60, (uint8) 100), 0);
            if (noteOffAt >= pos && noteOffAt < pos + n) midi.addEvent (MidiMessage::noteOff (1, 60), noteOffAt - pos);
            proc->processBlock (buf, midi);
            for (int ch = 0; ch < 2; ++ch) out.copyFrom (ch, pos, buf, ch, 0, n);
        }

        bool bad = false;
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < total; ++i)
                if (! std::isfinite (out.getSample (ch, i))) bad = true;

        const float peak = out.getMagnitude (0, total);
        const float rms = 0.5f * (out.getRMSLevel (0, 0, noteOffAt) + out.getRMSLevel (1, 0, noteOffAt));

        std::vector<float> mono ((size_t) noteOffAt);
        for (int i = 0; i < noteOffAt; ++i) mono[(size_t) i] = 0.5f * (out.getSample (0, i) + out.getSample (1, i));
        const int startAt = (int) (sr * 0.15);
        const float pitch = detectMidi (mono.data() + startAt, noteOffAt - startAt, sr);

        const float rmsDb = Decibels::gainToDecibels (rms, -120.0f);
        String flag;
        if (bad) flag << " NaN!";
        if (rmsDb < -45.0f) flag << " MUY BAJO";
        if (peak > 1.0f) flag << " CLIP";
        if (flag.isNotEmpty()) ++problems;

        std::cout << String (p).paddedLeft (' ', 3) << "  " << proc->getProgramName (p).paddedRight (' ', 28)
                  << " pico " << String (Decibels::gainToDecibels (peak, -120.0f), 1).paddedLeft (' ', 6) << " dB"
                  << "  rms " << String (rmsDb, 1).paddedLeft (' ', 6) << " dB"
                  << "  tono " << (pitch > 0 ? String (pitch, 1) : String ("-")).paddedLeft (' ', 5)
                  << flag << "\n";
    }
    std::cout << "\nProblemas: " << problems << "\n";
    proc->releaseResources();
    return 0;
}
