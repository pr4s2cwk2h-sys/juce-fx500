#pragma once

#include "DelayLines.h"
#include "ParameterSmoothers.h"
#include "../presets/PresetData.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

namespace se500
{
struct ReverbDelayParams
{
    bool enabled = true;
    ReverbType type = ReverbType::reverbHall;
    float reverbTimeSec = 2.0f;
    float hf = 5.0f;
    float preDelayMs = 20.0f;
    float earlySize = 2.0f;
    float earlyLiveness = 5.0f;
    float leftDelayMs = 250.0f;
    float rightDelayMs = 250.0f;
    float feedback = 25.0f;
    float balance = 50.0f;
    float reverbDelayBalance = 50.0f;
    float delayMix = 50.0f;
    float reverbMix = 50.0f;
    float mix = 40.0f;
    float levelDb = 0.0f;
};

class ReverbDelayStage
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const ReverbDelayParams& params);

private:
    void ensureStereo (juce::AudioBuffer<float>& buffer) const;
    void copyInput (const juce::AudioBuffer<float>& source, juce::AudioBuffer<float>& dest, int samples) const;
    void processDelay (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                       const ReverbDelayParams& params, float maxDelayMs, float mixPercent,
                       bool crossfeed, bool filteredEcho, int samples);
    void processReverb (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                        const ReverbDelayParams& params, ReverbType type, float mixPercent, int samples);
    void processEarlyReflections (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                  const ReverbDelayParams& params, ReverbType type, int samples);

    double fs = 44100.0;
    int scratchSamples = 0;
    StereoDelayLine delayLine;
    StereoDelayLine preDelayLine;
    StereoDelayLine earlyLine;
    juce::Reverb reverb;
    juce::AudioBuffer<float> tempA;
    juce::AudioBuffer<float> tempB;
    juce::AudioBuffer<float> tempC;
    std::array<float, 2> echoFilter {};
    LinearSmoother outputGain;
};
} // namespace se500
