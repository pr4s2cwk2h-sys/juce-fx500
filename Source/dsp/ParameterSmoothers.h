#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <cmath>

namespace se500
{
inline float percentToUnit (float value) noexcept
{
    return juce::jlimit (0.0f, 1.0f, value * 0.01f);
}

inline float dbToGain (float db) noexcept
{
    return juce::Decibels::decibelsToGain (db, -96.0f);
}

inline bool isFiniteBuffer (const juce::AudioBuffer<float>& buffer) noexcept
{
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        const auto* data = buffer.getReadPointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            if (! std::isfinite (data[sample]))
                return false;
    }

    return true;
}

class LinearSmoother
{
public:
    void reset (double sampleRate, double rampMs)
    {
        samplesRemaining = 0;
        current = target;
        rampSamples = juce::jmax (1, static_cast<int> (sampleRate * rampMs * 0.001));
    }

    void setCurrentAndTarget (float value) noexcept
    {
        current = value;
        target = value;
        step = 0.0f;
        samplesRemaining = 0;
    }

    void setTarget (float value) noexcept
    {
        if (std::abs (value - target) < 1.0e-9f)
            return;

        target = value;
        samplesRemaining = rampSamples;
        step = (target - current) / static_cast<float> (samplesRemaining);
    }

    float getNext() noexcept
    {
        if (samplesRemaining <= 0)
            return target;

        --samplesRemaining;
        current += step;
        if (samplesRemaining == 0)
            current = target;

        return current;
    }

private:
    float current = 0.0f;
    float target = 0.0f;
    float step = 0.0f;
    int rampSamples = 64;
    int samplesRemaining = 0;
};
} // namespace se500
