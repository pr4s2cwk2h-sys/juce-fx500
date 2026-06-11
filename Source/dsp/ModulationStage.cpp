#include "ModulationStage.h"

namespace se500
{
void ModulationStage::prepare (double sampleRate, int)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    delay.prepare (2, static_cast<int> (fs * 0.12));
    outputGain.setCurrentAndTarget (1.0f);
    outputGain.reset (fs, 8.0);
    reset();
}

void ModulationStage::reset()
{
    delay.reset();
    lfoPhase = 0.0f;
    feedbackState.fill (0.0f);
}

float ModulationStage::sine (float phase) noexcept
{
    return std::sin (phase * juce::MathConstants<float>::twoPi);
}

float ModulationStage::readDelayMs (int channel, float delayMs) const noexcept
{
    return delay.read (channel, delayMs * 0.001f * static_cast<float> (fs));
}

void ModulationStage::process (juce::AudioBuffer<float>& buffer, const ModulationParams& params)
{
    if (! params.enabled)
        return;

    juce::ScopedNoDenormals noDenormals;

    const auto samples = buffer.getNumSamples();
    const auto channels = juce::jmin (2, buffer.getNumChannels());
    if (channels <= 0)
        return;

    const auto speed = juce::jlimit (0.1f, 20.0f, params.speedHz);
    const auto phaseInc = speed / static_cast<float> (fs);
    const auto mix = percentToUnit (params.mix);
    const auto depth = percentToUnit (params.depth);
    const auto pmd = percentToUnit (params.pmd);
    const auto amd = percentToUnit (params.amd);
    const auto feedback = percentToUnit (params.feedback) * 0.92f;
    outputGain.setTarget (dbToGain (juce::jlimit (-41.0f, 6.0f, params.levelDb)));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto phase = lfoPhase;
        const auto lfoL = sine (phase);
        const auto lfoR = sine (phase + 0.25f);
        const auto level = outputGain.getNext();

        const auto inL = buffer.getSample (0, sample);
        const auto inR = channels > 1 ? buffer.getSample (1, sample) : inL;
        float wetL = inL;
        float wetR = inR;

        switch (params.type)
        {
            case ModType::chorus:
            {
                feedbackState[0] = 0.0f;
                feedbackState[1] = 0.0f;
                const auto baseMs = 18.0f;
                const auto depthMs = 11.0f * pmd;
                const auto delayedL = readDelayMs (0, baseMs + depthMs * (0.5f + 0.5f * lfoL));
                const auto delayedR = readDelayMs (1, baseMs + depthMs * (0.5f + 0.5f * lfoR));
                const auto ampL = 1.0f - amd * 0.35f * (0.5f + 0.5f * lfoL);
                const auto ampR = 1.0f - amd * 0.35f * (0.5f + 0.5f * lfoR);
                wetL = delayedL * ampL;
                wetR = delayedR * ampR;
                break;
            }

            case ModType::flanger:
            {
                const auto baseMs = juce::jlimit (0.2f, 15.0f, params.delayMs);
                const auto depthMs = 7.0f * depth;
                const auto delayedL = readDelayMs (0, baseMs + depthMs * (0.5f + 0.5f * lfoL));
                const auto delayedR = readDelayMs (1, baseMs + depthMs * (0.5f + 0.5f * lfoR));
                wetL = delayedL;
                wetR = delayedR;
                feedbackState[0] = wetL * feedback;
                feedbackState[1] = wetR * feedback;
                break;
            }

            case ModType::symphonic:
            {
                feedbackState[0] = 0.0f;
                feedbackState[1] = 0.0f;
                const auto wideDepth = 1.5f + 7.5f * depth;
                const auto tapL1 = readDelayMs (0, 8.0f + wideDepth * (0.5f + 0.5f * lfoL));
                const auto tapL2 = readDelayMs (1, 17.0f + wideDepth * (0.5f - 0.5f * lfoR));
                const auto tapL3 = readDelayMs (0, 27.0f + 0.5f * wideDepth * (0.5f + 0.5f * sine (phase + 0.58f)));
                const auto tapR1 = readDelayMs (1, 9.5f + wideDepth * (0.5f + 0.5f * lfoR));
                const auto tapR2 = readDelayMs (0, 19.0f + wideDepth * (0.5f - 0.5f * lfoL));
                const auto tapR3 = readDelayMs (1, 31.0f + 0.5f * wideDepth * (0.5f + 0.5f * sine (phase + 0.08f)));
                wetL = 0.48f * tapL1 + 0.34f * tapL2 + 0.18f * tapL3;
                wetR = 0.48f * tapR1 + 0.34f * tapR2 + 0.18f * tapR3;
                wetL += 0.08f * (tapR2 - tapL1);
                wetR += 0.08f * (tapL2 - tapR1);
                break;
            }

            case ModType::tremolo:
            {
                feedbackState[0] = 0.0f;
                feedbackState[1] = 0.0f;
                const auto phaseOffset = juce::jmap (juce::jlimit (-8.0f, 8.0f, params.phase), -8.0f, 8.0f, -0.5f, 0.5f);
                const auto ampL = 1.0f - depth * (0.5f + 0.5f * lfoL);
                const auto ampR = 1.0f - depth * (0.5f + 0.5f * sine (phase + phaseOffset));
                wetL = inL * ampL;
                wetR = inR * ampR;
                break;
            }
        }

        const auto outL = (inL * (1.0f - mix) + wetL * mix) * level;
        const auto outR = (inR * (1.0f - mix) + wetR * mix) * level;

        buffer.setSample (0, sample, outL);
        if (channels > 1)
            buffer.setSample (1, sample, outR);

        delay.push (0, inL + feedbackState[0]);
        delay.push (1, inR + feedbackState[1]);
        delay.advance();

        lfoPhase += phaseInc;
        if (lfoPhase >= 1.0f)
            lfoPhase -= 1.0f;
    }
}
} // namespace se500
