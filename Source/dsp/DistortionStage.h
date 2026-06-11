#pragma once

#include "ParameterSmoothers.h"

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
struct DistortionParams
{
    bool enabled = false;
    float drive = 0.0f;
    float gateThresholdDb = -80.0f;
    float lpfHz = 16000.0f;
    bool lpfThru = true;
    float levelDb = 0.0f;
};

class DistortionStage
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const DistortionParams& params);

private:
    double fs = 44100.0;
    std::array<float, 2> gateEnv {};
    std::array<float, 2> lpfState {};
    LinearSmoother outputGain;
};
} // namespace se500
