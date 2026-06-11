#include "dsp/CompressorStage.h"
#include "dsp/DistortionStage.h"
#include "dsp/EQStage.h"
#include "dsp/ModulationStage.h"
#include "dsp/ReverbDelayStage.h"
#include "dsp/VintageIO.h"

#include <iostream>

namespace
{
bool checkFinite (const juce::AudioBuffer<float>& buffer, const char* label)
{
    if (se500::isFiniteBuffer (buffer))
        return true;

    std::cerr << "Non-finite buffer after " << label << '\n';
    return false;
}

void fillTestSignal (juce::AudioBuffer<float>& buffer)
{
    buffer.clear();
    if (buffer.getNumSamples() > 0)
    {
        buffer.setSample (0, 0, 1.0f);
        buffer.setSample (1, 0, -1.0f);
    }

    for (int sample = 1; sample < buffer.getNumSamples(); ++sample)
    {
        const auto t = static_cast<float> (sample) / 44100.0f;
        const auto value = 0.2f * std::sin (2.0f * juce::MathConstants<float>::pi * 220.0f * t);
        buffer.setSample (0, sample, value);
        buffer.setSample (1, sample, -value * 0.7f);
    }
}
} // namespace

int runDSPRangeTests()
{
    constexpr auto sampleRate = 44100.0;
    constexpr auto blockSize = 1024;
    juce::AudioBuffer<float> buffer (2, blockSize);

    se500::CompressorStage comp;
    se500::DistortionStage dist;
    se500::EQStage eq;
    se500::ModulationStage mod;
    se500::ReverbDelayStage rev;
    se500::VintageIO io;

    comp.prepare (sampleRate, blockSize);
    dist.prepare (sampleRate, blockSize);
    eq.prepare (sampleRate, blockSize);
    mod.prepare (sampleRate, blockSize);
    rev.prepare (sampleRate, blockSize);
    io.prepare (sampleRate, blockSize);

    fillTestSignal (buffer);

    se500::VintageIOParams ioParams;
    ioParams.authentic441 = true;
    ioParams.quantize16Bit = true;
    ioParams.vintageNoise = true;
    io.processInput (buffer, ioParams);
    if (! checkFinite (buffer, "vintage input"))
        return 1;

    comp.process (buffer, { true, -60.0f, 3, 1.0f, 24.0f });
    if (! checkFinite (buffer, "compressor"))
        return 1;

    dist.process (buffer, { true, 100.0f, -30.0f, 400.0f, false, 6.0f });
    if (! checkFinite (buffer, "distortion"))
        return 1;

    eq.process (buffer, { true, 15.0f, -15.0f, 6300.0f, 15.0f, 6.0f });
    if (! checkFinite (buffer, "eq"))
        return 1;

    mod.process (buffer, { true, se500::ModType::symphonic, 20.0f, 100.0f, 100.0f, 100.0f, 15.0f, 100.0f, 100.0f, 8.0f, 6.0f });
    if (! checkFinite (buffer, "modulation"))
        return 1;

    se500::ReverbDelayParams revParams;
    revParams.enabled = true;
    revParams.type = se500::ReverbType::delayIntoReverb;
    revParams.leftDelayMs = 250.0f;
    revParams.rightDelayMs = 380.0f;
    revParams.feedback = 72.0f;
    revParams.delayMix = 70.0f;
    revParams.reverbTimeSec = 3.4f;
    revParams.reverbMix = 100.0f;
    rev.process (buffer, revParams);
    if (! checkFinite (buffer, "reverb/delay"))
        return 1;

    io.processOutput (buffer, ioParams);
    if (! checkFinite (buffer, "vintage output"))
        return 1;

    buffer.clear();
    for (int type = 0; type <= static_cast<int> (se500::ReverbType::delayIntoReverb); ++type)
    {
        revParams.type = static_cast<se500::ReverbType> (type);
        rev.process (buffer, revParams);
        if (! checkFinite (buffer, "reverb algorithm sweep"))
            return 1;
    }

    return 0;
}
