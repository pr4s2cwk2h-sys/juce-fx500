#pragma once

#include "ParameterSmoothers.h"

#include <juce_audio_basics/juce_audio_basics.h>

namespace se500
{
struct VintageIOParams
{
    float inputGainDb = 0.0f;
    float outputGainDb = 0.0f;
    bool authentic441 = false;
    bool quantize16Bit = false;
    bool vintageNoise = false;
    bool vintageBypassColour = false;
};

class VintageIO
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void processInput (juce::AudioBuffer<float>& buffer, const VintageIOParams& params);
    void processOutput (juce::AudioBuffer<float>& buffer, const VintageIOParams& params);
    void processBypassColour (juce::AudioBuffer<float>& buffer, const VintageIOParams& params);

private:
    float nextNoise() noexcept;
    void applyFilters (juce::AudioBuffer<float>& buffer, bool strongerColour);
    void applyQuantization (juce::AudioBuffer<float>& buffer, bool addDither);

    double fs = 44100.0;
    std::array<float, 2> hpState {};
    std::array<float, 2> hpLastInput {};
    std::array<float, 2> lpState {};
    uint32_t randomState = 0x13579bdfu;
    LinearSmoother inputGain;
    LinearSmoother outputGain;
};
} // namespace se500
