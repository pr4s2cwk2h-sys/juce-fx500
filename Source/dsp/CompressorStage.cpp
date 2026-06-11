#include "CompressorStage.h"

namespace se500
{
void CompressorStage::prepare (double sampleRate, int)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    outputGain.setCurrentAndTarget (1.0f);
    outputGain.reset (fs, 8.0);
    reset();
}

void CompressorStage::reset()
{
    envelope.fill (0.0f);
}

float CompressorStage::ratioFactorForIndex (int index) noexcept
{
    switch (juce::jlimit (0, 3, index))
    {
        case 0: return 0.5f;
        case 1: return 0.25f;
        case 2: return 0.125f;
        default: return 0.0f;
    }
}

void CompressorStage::process (juce::AudioBuffer<float>& buffer, const CompressorParams& params)
{
    if (! params.enabled)
        return;

    juce::ScopedNoDenormals noDenormals;

    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto samples = buffer.getNumSamples();
    const auto thresholdDb = juce::jlimit (-60.0f, 0.0f, params.thresholdDb);
    const auto ratioFactor = ratioFactorForIndex (params.ratioIndex);
    const auto attackMs = juce::jlimit (1.0f, 20.0f, params.attackMs);
    const auto attackCoeff = std::exp (-1.0f / static_cast<float> (0.001 * attackMs * fs));
    const auto releaseCoeff = std::exp (-1.0f / static_cast<float> (0.080 * fs));

    outputGain.setTarget (dbToGain (juce::jlimit (-41.0f, 24.0f, params.levelDb)));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto makeup = outputGain.getNext();

        for (int channel = 0; channel < channels; ++channel)
        {
            auto* data = buffer.getWritePointer (channel);
            const auto input = data[sample];
            const auto detector = std::abs (input);
            const auto coeff = detector > envelope[static_cast<size_t> (channel)] ? attackCoeff : releaseCoeff;
            envelope[static_cast<size_t> (channel)] = coeff * envelope[static_cast<size_t> (channel)] + (1.0f - coeff) * detector;

            const auto levelDb = juce::Decibels::gainToDecibels (envelope[static_cast<size_t> (channel)] + 1.0e-9f);
            auto gainDb = 0.0f;

            if (levelDb > thresholdDb)
            {
                const auto compressedDb = thresholdDb + (levelDb - thresholdDb) * ratioFactor;
                gainDb = compressedDb - levelDb;
            }

            data[sample] = input * dbToGain (gainDb) * makeup;
        }
    }
}
} // namespace se500
