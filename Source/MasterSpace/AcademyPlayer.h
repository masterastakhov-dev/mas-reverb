#pragma once

#include "MSEngine.h"
#include "AcademyAudio.h"
#include "AcademyScene.h"

#if MAS_ACADEMY_PERSONAL_SNARE
// Decode once per lesson build on the message thread, or once during offline baking.
inline juce::AudioBuffer<float> readAcademySnare()
{
    juce::WavAudioFormat format;
    auto stream = std::make_unique<juce::MemoryInputStream> (AcademyAudio::snare_wav, AcademyAudio::snare_wavSize, false);
    std::unique_ptr<juce::AudioFormatReader> reader (format.createReaderFor (stream.release(), true));
    juce::AudioBuffer<float> hit;
    if (reader && reader->sampleRate == 48000.0 && reader->lengthInSamples > 0 && reader->lengthInSamples <= 96000)
    {
        hit.setSize (2, int (reader->lengthInSamples));
        if (!reader->read (&hit, 0, hit.getNumSamples(), 0, true, true)) hit.setSize (2, 0);
    }
    return hit;
}
#endif

// Preview-only transport. The message thread builds and publishes immutable audio once.
// SHOW and session recall revoke playback without touching any musical parameter.
class AcademyPlayer
{
public:
    enum Mode { showMode, armed, playing, coursePlaying, bookPlaying };
    void show() { mode.store (showMode); }
    void arm() { int expected = showMode; mode.compare_exchange_strong (expected, armed); }
    bool available() const { return mode.load() != showMode; }
    void stop() { int expected = mode.load(); while ((expected == playing || expected == coursePlaying || expected == bookPlaying) && !mode.compare_exchange_weak (expected, armed)) {} }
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
    std::atomic<float> bookTime { 0 };
    std::atomic<int> bookLesson { 0 };
    std::atomic<float> bookValue { 0 };
    void configureControl (int chapter, const char* id, float value);
    std::unique_ptr<juce::Component> makePracticePanel(int page,juce::LookAndFeel& look);
    void chooseActivity(int activity, bool second);
    float lessonMeter(int side) const;
    float lessonMetric(int chapter,int channel) const;
    std::array<std::atomic<float>,2> stereoEnergy{};
    void adjustControl (const char* id, float value);
    static constexpr int meterBins = 96;
    std::array<std::atomic<float>,meterBins> envelope {};
    void playBook()
    {
        if (!available()) return;
        if (!published.load()) buildExample();
        if (!bookEngine)
        {
            bookEngine = std::make_unique<mspace::Engine>();
            bookEngine->setParams (bookParams());
            bookEngine->prepare (sourceRate);
        }
        int expected = armed;
        mode.compare_exchange_strong (expected, bookPlaying);
    }
    void resetAudio() { stop(); gain = 0; position = 0; coursePosition = 0; bridge = 0; lastOutput = {}; }
    std::atomic<int> delayMs { 5 };
    std::atomic<bool> dryOnly { false };
    enum Layer { room, early, late };
    std::atomic<Layer> layer { room };
    void render (juce::AudioBuffer<float>& output, double rate)
    {
        const int state = mode.load();
        if (state == bookPlaying || (bookGain > 0 && state != coursePlaying && state != playing))
        {
            if (rate > 0) renderBook (output, rate, state == bookPlaying);
            return;
        }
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
                output.addSample (ch, i, gain * (at (ch == 0 ? 0 : 5, position) + lateGain * at (ch + 1, position - delay)
                    + (earlyGain - lateGain) * at (ch + 3, position - delay)));
            position += step;
            if (position >= frames) position -= frames;
        }
    }
private:
    std::unique_ptr<juce::AudioProcessor> controlProcessor;
    juce::MidiBuffer controlMidi;
    std::unique_ptr<mspace::Engine> bookEngine;
    float bookGain = 0;
    int bookClock = 0;
    double bookPhase = 64;
    std::array<std::array<float,65>,2> bookBuffer {};
    mspace::Params bookParams() const
    {
        mspace::Params p;
        const int lesson = bookLesson.load();
        const float v = bookValue.load();
        p.mix = lesson == 0 ? 0.f : 0.62f;
        p.erLevelDb = lesson == 1 ? juce::jlimit (-60.f,12.f,v) : 0.f;
        p.lateOn = lesson != 1;
        p.depth = lesson == 2 ? juce::jlimit (0.f,1.f,v/100.f) : 0.35f;
        p.preDelayMs = lesson == 3 ? juce::jlimit (0.f,500.f,v) : 5.f;
        p.decay = lesson == 4 ? juce::jlimit (0.1f,30.f,v) : 1.2f;
        p.outputDb = lesson == 0 ? juce::jlimit (-36.f,0.f,v) : 0.f;
        return p;
    }
    void renderBook (juce::AudioBuffer<float>& out, double rate, bool active)
    {
        auto& b = bookBuffer;
        for (int n=0; n<out.getNumSamples(); ++n)
        {
            bookGain = juce::jlimit (0.f,1.f,bookGain + float ((active ? 1 : -1)/(0.008*rate)));
            if (bookGain == 0) { bookClock = 0; bookPhase = 64; break; }
            if (bookPhase >= 64)
            {
                bookPhase -= 64;
                for (int ch=0; ch<2; ++ch) b[ch][0] = b[ch][64];
                std::array<std::array<float,64>,2> sidechain;
                for (int j=1; j<=64; ++j)
                {
                    for (int ch=0; ch<2; ++ch) b[ch][j] = material.getSample (ch == 0 ? 0 : 5, bookClock);
                    for(int ch=0;ch<2;++ch)sidechain[ch][j-1]=material.getSample(ch==0?0:5,(bookClock+frames-19200)%frames);
                    bookClock = (bookClock+1) % frames;
                }
                bookTime.store (float(bookClock)/sourceRate,std::memory_order_relaxed);
                if (bookLesson.load() == 5 && controlProcessor)
                {
                    float* channels[] { b[0].data()+1, b[1].data()+1, sidechain[0].data(), sidechain[1].data() };
                    juce::AudioBuffer<float> audio (channels,4,64);
                    controlProcessor->processBlock (audio,controlMidi);
                    float midEnergy=0,sideEnergy=0;
                    for(int j=1;j<=64;++j){
                        const float mid=.5f*(b[0][j]+b[1][j]),side=.5f*(b[0][j]-b[1][j]);
                        midEnergy+=mid*mid;sideEnergy+=side*side;
                    }
                    stereoEnergy[0].store(midEnergy/64,std::memory_order_relaxed);
                    stereoEnergy[1].store(sideEnergy/64,std::memory_order_relaxed);
                    const int bin = ((bookClock+frames-64)%frames)*meterBins/frames;
                    const float peak = std::max(audio.getMagnitude(0,0,64),audio.getMagnitude(1,0,64));
                    const int nextBin = bookClock*meterBins/frames;
                    envelope[size_t(bin)].store (std::max(peak,envelope[size_t(bin)].load(std::memory_order_relaxed)),std::memory_order_relaxed);
                    if (bin!=nextBin) envelope[size_t(nextBin)].store(0,std::memory_order_relaxed);
                }
                else
                {
                    bookEngine->setParams (bookParams());
                    bookEngine->process (b[0].data()+1,b[1].data()+1,64);
                }
            }
            const int pos = int (bookPhase);
            for (int ch=0; ch<juce::jmin (2,out.getNumChannels()); ++ch)
                out.addSample (ch,n,bookGain*juce::jmap (float (bookPhase-pos),b[ch][pos],b[ch][pos+1]));
            bookPhase += sourceRate/rate;
        }
    }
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
        material.setSize (6, frames);
        material.clear();
       #if MAS_ACADEMY_PERSONAL_SNARE
        const auto hit = readAcademySnare();
        const int length = hit.getNumSamples();
        if (length == 0) return;
        const float scale = 0.32f / std::max (0.01f, hit.getMagnitude (0, length));
        for (int ch = 0; ch < 2; ++ch)
            material.copyFrom (ch == 0 ? 0 : 5, sourceRate / 50, hit.getReadPointer (ch), length, scale);
       #else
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
        material.copyFrom (5, 0, material, 0, 0, frames);
       #endif
        // A matched render with the late network muted isolates the early reflections.
        // Full minus early supplies the complementary late layer at identical gain.
        for (int first : { 1, 3 })
        {
            for (int ch : { first, first + 1 }) material.copyFrom (ch, 0, material, ch == first ? 0 : 5, 0, frames);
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
