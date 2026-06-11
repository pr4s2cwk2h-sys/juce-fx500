#include "EQStage.h"

namespace se500
{
void EQStage::Biquad::reset() noexcept
{
    z1 = 0.0f;
    z2 = 0.0f;
}

float EQStage::Biquad::process (float x) noexcept
{
    const auto y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
}

void EQStage::Biquad::setPeak (double sampleRate, float frequency, float q, float gainDb) noexcept
{
    const auto a = std::pow (10.0f, gainDb / 40.0f);
    const auto w0 = 2.0f * juce::MathConstants<float>::pi * frequency / static_cast<float> (sampleRate);
    const auto alpha = std::sin (w0) / (2.0f * q);
    const auto cosW0 = std::cos (w0);
    const auto norm = 1.0f / (1.0f + alpha / a);
    b0 = (1.0f + alpha * a) * norm;
    b1 = (-2.0f * cosW0) * norm;
    b2 = (1.0f - alpha * a) * norm;
    a1 = (-2.0f * cosW0) * norm;
    a2 = (1.0f - alpha / a) * norm;
}

void EQStage::Biquad::setLowShelf (double sampleRate, float frequency, float q, float gainDb) noexcept
{
    const auto a = std::pow (10.0f, gainDb / 40.0f);
    const auto w0 = 2.0f * juce::MathConstants<float>::pi * frequency / static_cast<float> (sampleRate);
    const auto sinW0 = std::sin (w0);
    const auto cosW0 = std::cos (w0);
    const auto alpha = sinW0 / (2.0f * q);
    const auto beta = 2.0f * std::sqrt (a) * alpha;
    const auto norm = 1.0f / ((a + 1.0f) + (a - 1.0f) * cosW0 + beta);
    b0 = a * ((a + 1.0f) - (a - 1.0f) * cosW0 + beta) * norm;
    b1 = 2.0f * a * ((a - 1.0f) - (a + 1.0f) * cosW0) * norm;
    b2 = a * ((a + 1.0f) - (a - 1.0f) * cosW0 - beta) * norm;
    a1 = -2.0f * ((a - 1.0f) + (a + 1.0f) * cosW0) * norm;
    a2 = ((a + 1.0f) + (a - 1.0f) * cosW0 - beta) * norm;
}

void EQStage::Biquad::setHighShelf (double sampleRate, float frequency, float q, float gainDb) noexcept
{
    const auto a = std::pow (10.0f, gainDb / 40.0f);
    const auto w0 = 2.0f * juce::MathConstants<float>::pi * frequency / static_cast<float> (sampleRate);
    const auto sinW0 = std::sin (w0);
    const auto cosW0 = std::cos (w0);
    const auto alpha = sinW0 / (2.0f * q);
    const auto beta = 2.0f * std::sqrt (a) * alpha;
    const auto norm = 1.0f / ((a + 1.0f) - (a - 1.0f) * cosW0 + beta);
    b0 = a * ((a + 1.0f) + (a - 1.0f) * cosW0 + beta) * norm;
    b1 = -2.0f * a * ((a - 1.0f) + (a + 1.0f) * cosW0) * norm;
    b2 = a * ((a + 1.0f) + (a - 1.0f) * cosW0 - beta) * norm;
    a1 = 2.0f * ((a - 1.0f) - (a + 1.0f) * cosW0) * norm;
    a2 = ((a + 1.0f) - (a - 1.0f) * cosW0 - beta) * norm;
}

void EQStage::prepare (double sampleRate, int)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    outputGain.setCurrentAndTarget (1.0f);
    outputGain.reset (fs, 8.0);
    reset();
}

void EQStage::reset()
{
    for (auto& filter : low)  filter.reset();
    for (auto& filter : mid)  filter.reset();
    for (auto& filter : high) filter.reset();
}

void EQStage::process (juce::AudioBuffer<float>& buffer, const EQParams& params)
{
    if (! params.enabled)
        return;

    juce::ScopedNoDenormals noDenormals;

    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto samples = buffer.getNumSamples();
    const auto lowGain = juce::jlimit (-15.0f, 15.0f, params.lowGainDb);
    const auto midGain = juce::jlimit (-15.0f, 15.0f, params.midGainDb);
    const auto highGain = juce::jlimit (-15.0f, 15.0f, params.highGainDb);
    const auto midFreq = juce::jlimit (400.0f, 6300.0f, params.midFreqHz);

    for (int channel = 0; channel < channels; ++channel)
    {
        low[static_cast<size_t> (channel)].setLowShelf (fs, 280.0f, 0.707f, lowGain);
        mid[static_cast<size_t> (channel)].setPeak (fs, midFreq, 0.9f, midGain);
        high[static_cast<size_t> (channel)].setHighShelf (fs, 4500.0f, 0.707f, highGain);
    }

    outputGain.setTarget (dbToGain (juce::jlimit (-41.0f, 6.0f, params.levelDb)));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto level = outputGain.getNext();
        for (int channel = 0; channel < channels; ++channel)
        {
            auto* data = buffer.getWritePointer (channel);
            auto y = data[sample];
            y = low[static_cast<size_t> (channel)].process (y);
            y = mid[static_cast<size_t> (channel)].process (y);
            y = high[static_cast<size_t> (channel)].process (y);
            data[sample] = y * level;
        }
    }
}
} // namespace se500
