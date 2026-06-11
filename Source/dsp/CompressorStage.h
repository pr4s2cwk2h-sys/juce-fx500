#pragma once

#include "ParameterSmoothers.h"

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
struct CompressorParams
{
    bool enabled = true;
    float thresholdDb = -24.0f;
    int ratioIndex = 0;
    float attackMs = 5.0f;
    float levelDb = 0.0f;
};

class CompressorStage
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const CompressorParams& params);

private:
    static float ratioFactorForIndex (int index) noexcept;

    double fs = 44100.0;
    std::array<float, 2> envelope {};
    LinearSmoother outputGain;
};
} // namespace se500
