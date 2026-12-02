// Rebuild the listening examples with the shipping processor on the message thread.
static int renderAcademyCourse (const juce::File& destination)
{
    constexpr int rate = 32000, duration = 80000, block = 128;
   #if MAS_ACADEMY_PERSONAL_SNARE
    juce::WavAudioFormat wav;
    auto input = destination.getSiblingFile ("snare-32000.wav").createInputStream();
    if (!input) return 6;
    std::unique_ptr<juce::AudioFormatReader> reader (wav.createReaderFor (input.release(), true));
    if (!reader || reader->sampleRate != rate || reader->lengthInSamples < 2 || reader->lengthInSamples > rate*2) return 6;
    juce::AudioBuffer<float> hit (2, int (reader->lengthInSamples));
    if (!reader->read (&hit, 0, hit.getNumSamples(), 0, true, true)) return 6;
    const float snareGain = 0.45f / std::max (0.01f, hit.getMagnitude (0, hit.getNumSamples()));
   #endif
    auto stream = destination.createOutputStream();
    if (!stream) return 1;
    stream->setPosition (0); stream->truncate();
    juce::OggVorbisAudioFormat format;
    std::unique_ptr<juce::AudioFormatWriter> writer (format.createWriterFor (stream.get(),rate,2,16,{},6));
    if (!writer) return 1;
    stream.release();
    juce::TemporaryFile impulseFile (destination.getSiblingFile ("academy-reference.wav"));
    {
        auto irStream=impulseFile.getFile().createOutputStream();
        if (!irStream) return 4;
        juce::WavAudioFormat wav;
        std::unique_ptr<juce::AudioFormatWriter> irWriter (wav.createWriterFor (irStream.get(),rate,2,16,{},0));
        if (!irWriter) return 4;
        irStream.release();
        juce::Random rng (7711);
        juce::AudioBuffer<float> ir (2,rate);
        for (int ch=0;ch<2;++ch) for (int n=0;n<rate;++n)
            ir.setSample (ch,n,(rng.nextFloat()-0.5f)*0.024f*std::exp (-3.f*n/rate));
        if (!irWriter->writeFromAudioSampleBuffer (ir,0,rate)) return 4;
    }
    for (const auto& drill : academyCourse::drills)
    {
        juce::AudioBuffer<float> pair (2,duration*2);
        for (int take : {0,1})
        {
            auto processor = std::make_unique<MasterSpaceAudioProcessor>();
            auto set = [&] (const char* id,float v) {
                auto* param = processor->apvts.getParameter (id);
                if (!param) throw std::runtime_error (id);
                param->setValueNotifyingHost (param->convertTo0to1 (v));
            };
            const int chapter = drill.chapter;
            set ("tail",chapter == 7); set ("algo",1); set ("mix",55); set ("decay",1.3f);
            if (chapter == 2) set ("lateon",0);
            if (chapter == 3 || chapter == 5) { set ("eron",0); set ("mix",85); }
            if (chapter == 4) { set ("lfmult",2); set ("lmmult",0.5f); set ("hmmult",2); set ("hfmult",0.5f); }
            if (chapter == 8) { set ("duckon",1); set ("duckmode",2); set ("duckamount",13); set ("duckthresh",-19); }
            if (chapter == 9) { set ("rgon",1); set ("rgmax",9); set ("rglate",100); set ("rgearly",100); set ("rgtarget",0); set ("rgmode",1); set ("rgselect",0); set ("rgattack",5); set ("rgmatch",0); set ("mix",100); set ("decay",4); }
            if (chapter == 10) { set ("hcon",1); set ("hcmode",juce::String (drill.id)=="hcdrive" ? 0 : 1); set ("hcdrive",60); set ("hcmdrive",60); set ("hcsdrive",60); }
            if (chapter == 11) { set ("cpon",1); set ("cprouting",1); set ("cpmthr",-35); set ("cpsthr",-38); set ("cpmratio",5); set ("cpsratio",5); }
            if (chapter == 12) { set ("eqon",1); set ("eqw1u",1); set ("eqw1t",juce::String (drill.id)=="eqw1s" ? 3 : 0); set ("eqw1f",700); set ("eqw1g",-7); set ("eqw1d",juce::String (drill.id)=="eqw1h" || juce::String (drill.id)=="eqw1m"); set ("eqw1h",-42); }
            if (juce::String (drill.id) == "irlength")
            {
                if (!processor->loadImpulseResponse (impulseFile.getFile())) return 5;
                set ("mode",1);
            }
            set (drill.id,take == 0 ? drill.a : drill.b);
            processor->setNonRealtime (true); processor->setRateAndBufferSizeDetails (rate,block);
            processor->prepareToPlay (rate,block);
           #if !MAS_ACADEMY_PERSONAL_SNARE
            juce::Random random (39175);
           #endif
            juce::MidiBuffer midi;
            juce::AudioBuffer<float> audio (2,block);
            for (int start = -2048; start < duration; start += block)
            {
                const int n = juce::jmin (block,duration-start);
                audio.setSize (2,n,false,false,true); audio.clear();
                for (int i=0;i<n;++i)
                {
                    const int sample=start+i;
                   #if MAS_ACADEMY_PERSONAL_SNARE
                    // Leave room for the transport fade-in before the first transient.
                    const int frame = sample - rate / 50;
                    if (frame < 0 || frame >= hit.getNumSamples()) continue;
                    for (int ch = 0; ch < 2; ++ch)
                        audio.setSample (ch, i, snareGain * hit.getSample (ch, frame));
                   #else
                    if (sample<0 || sample>=rate) continue;
                    const double time=double(sample)/rate;
                    const double t=double(sample%(rate/3))/rate;
                    const auto noise=(random.nextFloat()*2-1)*std::exp(-t*45);
                    for (int ch=0;ch<2;++ch)
                    {
                        const double f=ch==0?196:246.94;
                        double tone=0;
                        for (int h=1;h<=8;++h) tone+=std::sin (juce::MathConstants<double>::twoPi*f*h*time)/h;
                        const double env=std::min(1.,t*500)*std::exp(-t*(chapter==5?3:9));
                        if (chapter==9) { audio.setSample(ch,i,float((random.nextFloat()-0.5f)*0.45f)); continue; }
                        audio.setSample(ch,i,float((0.2*tone*env+0.12*noise)*(sample<rate/3?0.35:1.)));
                    }
                   #endif
                }
                processor->processBlock (audio,midi);
                if (start>=0) for(int ch=0;ch<2;++ch) pair.copyFrom(ch,take*duration+start,audio,ch,0,n);
            }
            for(int ch=0;ch<2;++ch) pair.applyGainRamp(ch,(take+1)*duration-640,640,1,0);
        }
        // One scale for both takes preserves the change in loudness caused by the control.
        const float peak=pair.getMagnitude (0,pair.getNumSamples());
        if (!std::isfinite (peak) || peak<=0) return 2;
        double delta=0, energy=0;
        for(int ch=0;ch<2;++ch) for(int n=0;n<duration;++n)
        {
            const double a = pair.getSample(ch,n), b=pair.getSample(ch,n+duration);
            delta+=(a-b)*(a-b); energy+=a*a+b*b;
        }
        std::printf ("%s %.2f dB relative difference\n",drill.id,10*std::log10 ((delta+1.e-30)/(energy+1.e-30)));
        pair.applyGain (juce::jmin (1.f,0.65f/peak));
        if (!writer->writeFromAudioSampleBuffer (pair,0,pair.getNumSamples())) return 3;
    }
    return 0;
}
