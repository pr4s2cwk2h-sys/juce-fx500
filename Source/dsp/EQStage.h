#pragma once

#include "ParameterSmoothers.h"

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
struct EQParams
{
    bool enabled = true;
    float lowGainDb = 0.0f;
    float midGainDb = 0.0f;
    float midFreqHz = 1000.0f;
    float highGainDb = 0.0f;
    float levelDb = 0.0f;
};

class EQStage
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const EQParams& params);

private:
    struct Biquad
    {
        void reset() noexcept;
        float process (float x) noexcept;
        void setPeak (double sampleRate, float frequency, float q, float gainDb) noexcept;
        void setLowShelf (double sampleRate, float frequency, float q, float gainDb) noexcept;
        void setHighShelf (double sampleRate, float frequency, float q, float gainDb) noexcept;

        float b0 = 1.0f;
        float b1 = 0.0f;
        float b2 = 0.0f;
        float a1 = 0.0f;
        float a2 = 0.0f;
        float z1 = 0.0f;
        float z2 = 0.0f;
    };

    double fs = 44100.0;
    std::array<Biquad, 2> low;
    std::array<Biquad, 2> mid;
    std::array<Biquad, 2> high;
    LinearSmoother outputGain;
};
} // namespace se500
