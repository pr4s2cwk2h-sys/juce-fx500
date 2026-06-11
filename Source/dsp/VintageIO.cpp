#include "VintageIO.h"

namespace se500
{
void VintageIO::prepare (double sampleRate, int)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    inputGain.setCurrentAndTarget (1.0f);
    outputGain.setCurrentAndTarget (1.0f);
    inputGain.reset (fs, 5.0);
    outputGain.reset (fs, 5.0);
    reset();
}

void VintageIO::reset()
{
    hpState.fill (0.0f);
    hpLastInput.fill (0.0f);
    lpState.fill (0.0f);
    randomState = 0x13579bdfu;
}

float VintageIO::nextNoise() noexcept
{
    randomState = randomState * 1664525u + 1013904223u;
    const auto a = static_cast<float> ((randomState >> 8) & 0x00ffffffu) / static_cast<float> (0x01000000u);
    randomState = randomState * 1664525u + 1013904223u;
    const auto b = static_cast<float> ((randomState >> 8) & 0x00ffffffu) / static_cast<float> (0x01000000u);
    return a - b;
}

void VintageIO::applyFilters (juce::AudioBuffer<float>& buffer, bool strongerColour)
{
    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto samples = buffer.getNumSamples();
    const auto hpHz = strongerColour ? 34.0f : 18.0f;
    const auto lpHz = strongerColour ? 15500.0f : 19000.0f;
    const auto hpCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * hpHz / static_cast<float> (fs));
    const auto lpCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * lpHz / static_cast<float> (fs));

    for (int channel = 0; channel < channels; ++channel)
    {
        auto* data = buffer.getWritePointer (channel);
        auto& hpY = hpState[static_cast<size_t> (channel)];
        auto& hpX = hpLastInput[static_cast<size_t> (channel)];
        auto& lpY = lpState[static_cast<size_t> (channel)];

        for (int sample = 0; sample < samples; ++sample)
        {
            const auto x = data[sample];
            const auto highPassed = hpCoeff * (hpY + x - hpX);
            hpY = highPassed;
            hpX = x;
            lpY = (1.0f - lpCoeff) * highPassed + lpCoeff * lpY;
            data[sample] = lpY;
        }
    }
}

void VintageIO::applyQuantization (juce::AudioBuffer<float>& buffer, bool addDither)
{
    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto samples = buffer.getNumSamples();
    constexpr auto scale = 32767.0f;

    for (int channel = 0; channel < channels; ++channel)
    {
        auto* data = buffer.getWritePointer (channel);
        for (int sample = 0; sample < samples; ++sample)
        {
            const auto dither = addDither ? nextNoise() / scale : 0.0f;
            const auto clipped = juce::jlimit (-1.0f, 1.0f, data[sample] + dither);
            data[sample] = std::round (clipped * scale) / scale;
        }
    }
}

void VintageIO::processInput (juce::AudioBuffer<float>& buffer, const VintageIOParams& params)
{
    juce::ScopedNoDenormals noDenormals;

    inputGain.setTarget (dbToGain (juce::jlimit (-24.0f, 24.0f, params.inputGainDb)));

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto gain = inputGain.getNext();
        for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
            buffer.setSample (channel, sample, buffer.getSample (channel, sample) * gain);
    }

    if (params.authentic441)
        applyFilters (buffer, false);

    if (params.vintageNoise)
    {
        constexpr auto noiseGain = 0.000018f;
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
                buffer.addSample (channel, sample, nextNoise() * noiseGain);
    }
}

void VintageIO::processOutput (juce::AudioBuffer<float>& buffer, const VintageIOParams& params)
{
    if (params.authentic441)
        applyFilters (buffer, false);

    if (params.quantize16Bit)
        applyQuantization (buffer, true);

    outputGain.setTarget (dbToGain (juce::jlimit (-24.0f, 24.0f, params.outputGainDb)));

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto gain = outputGain.getNext();
        for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
            buffer.setSample (channel, sample, buffer.getSample (channel, sample) * gain);
    }
}

void VintageIO::processBypassColour (juce::AudioBuffer<float>& buffer, const VintageIOParams& params)
{
    if (! params.vintageBypassColour)
        return;

    applyFilters (buffer, true);
    if (params.quantize16Bit)
        applyQuantization (buffer, true);
}
} // namespace se500
