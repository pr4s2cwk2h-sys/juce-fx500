#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
class StereoDelayLine
{
public:
    void prepare (int channelsToUse, int maxDelaySamplesToUse)
    {
        channels = juce::jlimit (1, 2, channelsToUse);
        maxDelaySamples = juce::jmax (1, maxDelaySamplesToUse + 4);
        buffer.setSize (channels, maxDelaySamples, false, true, true);
        reset();
    }

    void reset()
    {
        buffer.clear();
        writePosition = 0;
    }

    float read (int channel, float delaySamples) const noexcept
    {
        const auto channelToRead = juce::jlimit (0, channels - 1, channel);
        const auto delay = juce::jlimit (0.0f, static_cast<float> (maxDelaySamples - 3), delaySamples);
        auto readPosition = static_cast<float> (writePosition) - delay;

        while (readPosition < 0.0f)
            readPosition += static_cast<float> (maxDelaySamples);

        const auto index0 = static_cast<int> (readPosition) % maxDelaySamples;
        const auto index1 = (index0 + 1) % maxDelaySamples;
        const auto frac = readPosition - static_cast<float> (index0);
        const auto* data = buffer.getReadPointer (channelToRead);
        return data[index0] + (data[index1] - data[index0]) * frac;
    }

    void push (int channel, float value) noexcept
    {
        buffer.setSample (juce::jlimit (0, channels - 1, channel), writePosition, value);
    }

    void advance() noexcept
    {
        writePosition = (writePosition + 1) % maxDelaySamples;
    }

private:
    juce::AudioBuffer<float> buffer;
    int channels = 2;
    int maxDelaySamples = 1;
    int writePosition = 0;
};
} // namespace se500
