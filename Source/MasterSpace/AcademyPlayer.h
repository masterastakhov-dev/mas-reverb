#pragma once

#include "MSEngine.h"
#include "AcademyAudio.h"

// Preview-only transport. The message thread builds and publishes immutable audio once.
// SHOW and session recall revoke playback without touching any musical parameter.
class AcademyPlayer
{
public:
    enum Mode { showMode, armed, playing, coursePlaying };
    void show() { mode.store (showMode); }
    void arm() { int expected = showMode; mode.compare_exchange_strong (expected, armed); }
    bool available() const { return mode.load() != showMode; }
    void stop() { int expected = mode.load(); while ((expected == playing || expected == coursePlaying) && !mode.compare_exchange_weak (expected, armed)) {} }
    void play()
    {
        if (!available()) return;
        if (!published.load()) buildExample();
        int expected = armed;
        mode.compare_exchange_strong (expected, playing);
    }
    // Message thread publishes complete stereo takes through a single-producer mailbox.
    bool playTake (int index, bool second)
    {
        if (!available() || index < 0) return false;
        juce::OggVorbisAudioFormat format;
        auto input = std::make_unique<juce::MemoryInputStream> (AcademyAudio::academy_course_ogg, AcademyAudio::academy_course_oggSize, false);
        std::unique_ptr<juce::AudioFormatReader> reader (format.createReaderFor (input.release(), true));
        const auto offset = (int64_t(index)*2 + int(second))*takeFrames;
        if (!reader || offset+takeFrames > reader->lengthInSamples) return false;
        auto& next = takes[size_t(writeSlot)];
        next.setSize (2,takeFrames);
        if (!reader->read (&next,0,takeFrames,offset,true,true)) return false;
        writeSlot = mailbox.exchange (writeSlot | dirty) & 3;
        int expected = armed;
        mode.compare_exchange_strong (expected, coursePlaying);
        return mode.load() == coursePlaying;
    }
    void resetAudio() { stop(); gain = 0; position = 0; coursePosition = 0; bridge = 0; lastOutput = {}; }
    std::atomic<int> delayMs { 5 };
    std::atomic<bool> dryOnly { false };
    enum Layer { room, early, late };
    std::atomic<Layer> layer { room };
    void render (juce::AudioBuffer<float>& output, double rate)
    {
        const int state = mode.load();
        const bool running = state == playing || state == coursePlaying;
        if (rate <= 0) return;
        if (state == coursePlaying && (mailbox.load() & dirty))
        {
            readSlot = mailbox.exchange (readSlot) & 3;
            coursePosition = 0;
            bridgeFrom = lastOutput;
            bridge = 1;
            gain = 0;
        }
        if (running) usingTake = state == coursePlaying;
        if (usingTake)
        {
            if (!running && gain == 0) return;
            auto& clip = takes[size_t(readSlot)];
            const float ramp = float (1.0 / (0.008*rate));
            for (int i=0;i<output.getNumSamples();++i)
            {
                gain = juce::jlimit (0.f,1.f,gain+(running?ramp:-ramp));
                bridge = std::max (0.f,bridge-ramp);
                if (!gain && !bridge) { lastOutput = {}; break; }
                const int n = int(coursePosition);
                for (int ch=0;ch<juce::jmin (2, output.getNumChannels());++ch)
                {
                    const auto* v = clip.getReadPointer (ch);
                    lastOutput[size_t(ch)] = gain*juce::jmap (float(coursePosition-n),v[n],v[(n+1)%takeFrames])
                                           + bridge*bridgeFrom[size_t(ch)];
                    output.addSample (ch,i,lastOutput[size_t(ch)]);
                }
                coursePosition += 32000.0/rate;
                if (coursePosition >= takeFrames) coursePosition -= takeFrames;
            }
            return;
        }
        if ((!running && gain == 0) || rate <= 0 || !published.load()) return;
        const double step = sourceRate / rate;
        const float fade = static_cast<float> (1.0 / (0.008 * rate));
        const float targetDelay = delayMs.load() * sourceRate / 1000.f;
        const float targetWet = dryOnly.load() ? 0.f : 1.f;
        const auto selected = layer.load();
        const float targetEarly = selected == late ? 0.f : targetWet;
        const float targetLate = selected == early ? 0.f : targetWet;
        if (gain == 0) { delay = targetDelay; earlyGain = targetEarly; lateGain = targetLate; }
        for (int i = 0; i < output.getNumSamples(); ++i)
        {
            gain = juce::jlimit (0.f, 1.f, gain + (running ? fade : -fade));
            if (gain == 0) { position = 0; break; }
            delay += juce::jlimit (-0.25f, 0.25f, targetDelay - delay);
            earlyGain += juce::jlimit (-fade, fade, targetEarly - earlyGain);
            lateGain += juce::jlimit (-fade, fade, targetLate - lateGain);
            for (int ch = 0; ch < juce::jmin (2, output.getNumChannels()); ++ch)
                output.addSample (ch, i, gain * (at (0, position) + lateGain * at (ch + 1, position - delay)
                    + (earlyGain - lateGain) * at (ch + 3, position - delay)));
            position += step;
            if (position >= frames) position -= frames;
        }
    }
private:
    static constexpr int takeFrames = 80000, dirty = 4;
    std::array<juce::AudioBuffer<float>,3> takes;
    std::atomic<int> mailbox { 1 };
    int writeSlot = 2, readSlot = 0;
    bool usingTake = false;
    double coursePosition = 0;
    std::array<float,2> lastOutput {}, bridgeFrom {};
    float bridge = 0;
    static constexpr int sourceRate = 48000, frames = sourceRate * 3;
    std::atomic<int> mode { showMode };
    std::atomic<bool> published { false };
    juce::AudioBuffer<float> material;
    float gain = 0, delay = 0, earlyGain = 1, lateGain = 1;
    double position = 0;
    float at (int ch, double pos) const
    {
        if (pos < 0 || pos >= frames - 1) return 0;
        const int n = static_cast<int> (pos);
        const auto* s = material.getReadPointer (ch);
        return s[n] + static_cast<float> (pos - n) * (s[n+1] - s[n]);
    }
    void buildExample()
    {
        material.setSize (5, frames);
        material.clear();
        uint32_t seed = 1926;
        for (int hit : { 0, 16000, 24000, 32000 })
            for (int n = 0; n < 12000; ++n)
            {
                seed = seed * 1664525u + 1013904223u;
                const double t = double (n) / sourceRate;
                const double noise = double (seed) / 2147483648.0 - 1;
                const float sample = static_cast<float> (std::min (1., n / 24.) *
                    (0.14 * noise * std::exp (-t*28) + 0.11 * std::sin (t*1160) * std::exp (-t*34)));
                material.addSample (0, hit+n, sample);
            }
        // A matched render with the late network muted isolates the early reflections.
        // Full minus early supplies the complementary late layer at identical gain.
        for (int first : { 1, 3 })
        {
            for (int ch : { first, first + 1 }) material.copyFrom (ch, 0, material, 0, 0, frames);
            auto engine = std::make_unique<mspace::Engine>();
            mspace::Params scene;
            scene.mix = 1; scene.decay = 0.85f; scene.lateOn = first == 1;
            engine->setParams (scene);
            engine->prepare (sourceRate);
            engine->process (material.getWritePointer (first), material.getWritePointer (first+1), frames);
            for (int ch : { first, first+1 }) material.applyGainRamp (ch, frames-4800, 4800, 1.f, 0.f);
        }
        published.store (true);
    }
};
