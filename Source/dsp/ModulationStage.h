#pragma once

#include "DelayLines.h"
#include "ParameterSmoothers.h"
#include "../presets/PresetData.h"

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
struct ModulationParams
{
    bool enabled = true;
    ModType type = ModType::chorus;
    float speedHz = 0.8f;
    float pmd = 30.0f;
    float amd = 0.0f;
    float depth = 40.0f;
    float delayMs = 4.0f;
    float feedback = 0.0f;
    float mix = 35.0f;
    float phase = 0.0f;
    float levelDb = 0.0f;
};

class ModulationStage
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const ModulationParams& params);

private:
    float readDelayMs (int channel, float delayMs) const noexcept;
    static float sine (float phase) noexcept;

    double fs = 44100.0;
    StereoDelayLine delay;
    float lfoPhase = 0.0f;
    std::array<float, 2> feedbackState {};
    LinearSmoother outputGain;
};
} // namespace se500
