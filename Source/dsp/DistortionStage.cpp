#include "DistortionStage.h"

namespace se500
{
void DistortionStage::prepare (double sampleRate, int)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    outputGain.setCurrentAndTarget (1.0f);
    outputGain.reset (fs, 6.0);
    reset();
}

void DistortionStage::reset()
{
    gateEnv.fill (0.0f);
    lpfState.fill (0.0f);
}

void DistortionStage::process (juce::AudioBuffer<float>& buffer, const DistortionParams& params)
{
    if (! params.enabled)
        return;

    juce::ScopedNoDenormals noDenormals;

    const auto channels = juce::jmin (2, buffer.getNumChannels());
    const auto samples = buffer.getNumSamples();
    const auto driveUnit = percentToUnit (params.drive);
    const auto inputGain = dbToGain (driveUnit * 38.0f);
    const auto hardBlend = juce::jlimit (0.0f, 0.65f, driveUnit * 0.65f);
    const auto gateThreshold = dbToGain (juce::jlimit (-80.0f, -30.0f, params.gateThresholdDb));
    const auto gateAttack = std::exp (-1.0f / static_cast<float> (0.002 * fs));
    const auto gateRelease = std::exp (-1.0f / static_cast<float> (0.050 * fs));
    const auto cutoff = juce::jlimit (400.0f, 16000.0f, params.lpfHz);
    const auto lpfCoeff = params.lpfThru ? 0.0f : std::exp (-2.0f * juce::MathConstants<float>::pi * cutoff / static_cast<float> (fs));

    outputGain.setTarget (dbToGain (juce::jlimit (-41.0f, 6.0f, params.levelDb)));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto level = outputGain.getNext();

        for (int channel = 0; channel < channels; ++channel)
        {
            auto* data = buffer.getWritePointer (channel);
            auto x = data[sample];

            const auto detector = std::abs (x);
            const auto coeff = detector > gateEnv[static_cast<size_t> (channel)] ? gateAttack : gateRelease;
            gateEnv[static_cast<size_t> (channel)] = coeff * gateEnv[static_cast<size_t> (channel)] + (1.0f - coeff) * detector;
            const auto gateOpen = gateEnv[static_cast<size_t> (channel)] >= gateThreshold;
            x *= gateOpen ? 1.0f : 0.08f;

            const auto driven = x * inputGain;
            const auto soft = std::tanh (driven);
            const auto hard = juce::jlimit (-0.82f, 0.82f, driven * 0.62f);
            auto y = soft * (1.0f - hardBlend) + hard * hardBlend;

            if (! params.lpfThru)
            {
                auto& z = lpfState[static_cast<size_t> (channel)];
                z = (1.0f - lpfCoeff) * y + lpfCoeff * z;
                y = z;
            }

            data[sample] = y * level;
        }
    }
}
} // namespace se500
