#include "ReverbDelayStage.h"

namespace se500
{
namespace
{
bool isReverbAlgorithm (ReverbType type) noexcept
{
    return type == ReverbType::reverbHall || type == ReverbType::reverbRoom
           || type == ReverbType::reverbVocal || type == ReverbType::reverbPlate;
}

bool isEarlyAlgorithm (ReverbType type) noexcept
{
    return type == ReverbType::earlyHall || type == ReverbType::earlyRandom
           || type == ReverbType::earlyReverse || type == ReverbType::earlyPlate;
}

void applyBalance (float balance, float& left, float& right) noexcept
{
    const auto b = juce::jlimit (0.0f, 100.0f, balance);
    const auto leftGain = b <= 50.0f ? 1.0f : juce::jmap (b, 50.0f, 100.0f, 1.0f, 0.0f);
    const auto rightGain = b >= 50.0f ? 1.0f : juce::jmap (b, 0.0f, 50.0f, 0.0f, 1.0f);
    left *= leftGain;
    right *= rightGain;
}

juce::Reverb::Parameters makeReverbParameters (const ReverbDelayParams& params, ReverbType type, float mixPercent)
{
    juce::Reverb::Parameters p;
    const auto time = juce::jlimit (0.3f, 40.0f, params.reverbTimeSec);
    const auto timeNorm = std::log (time / 0.3f) / std::log (40.0f / 0.3f);
    const auto hf = juce::jlimit (1.0f, 10.0f, params.hf);

    p.roomSize = juce::jlimit (0.05f, 1.0f, 0.12f + 0.88f * timeNorm);
    p.damping = juce::jlimit (0.05f, 0.92f, 0.86f - hf * 0.065f);
    p.width = 0.85f;
    p.wetLevel = percentToUnit (mixPercent);
    p.dryLevel = 1.0f - p.wetLevel;
    p.freezeMode = 0.0f;

    switch (type)
    {
        case ReverbType::reverbHall:
            break;
        case ReverbType::reverbRoom:
            p.roomSize *= 0.55f;
            p.width = 0.55f;
            p.damping = juce::jlimit (0.1f, 0.95f, p.damping + 0.1f);
            break;
        case ReverbType::reverbVocal:
            p.roomSize *= 0.72f;
            p.width = 0.65f;
            p.damping = juce::jlimit (0.1f, 0.95f, p.damping + 0.05f);
            break;
        case ReverbType::reverbPlate:
        case ReverbType::delayIntoReverb:
        case ReverbType::reverbIntoDelay:
        case ReverbType::reverbPlusDelay:
            p.roomSize = juce::jlimit (0.2f, 1.0f, p.roomSize * 0.82f + 0.18f);
            p.width = 0.95f;
            p.damping = juce::jlimit (0.03f, 0.72f, p.damping * 0.65f);
            break;
        case ReverbType::earlyHall:
        case ReverbType::earlyRandom:
        case ReverbType::earlyReverse:
        case ReverbType::earlyPlate:
        case ReverbType::delay:
        case ReverbType::echo:
            break;
    }

    return p;
}

const std::array<float, 10>& tapsForType (ReverbType type)
{
    static const std::array<float, 10> hall    { 0.011f, 0.017f, 0.023f, 0.031f, 0.043f, 0.059f, 0.071f, 0.089f, 0.113f, 0.151f };
    static const std::array<float, 10> random  { 0.007f, 0.029f, 0.013f, 0.061f, 0.037f, 0.097f, 0.021f, 0.149f, 0.083f, 0.181f };
    static const std::array<float, 10> reverse { 0.014f, 0.026f, 0.041f, 0.057f, 0.073f, 0.096f, 0.121f, 0.153f, 0.184f, 0.218f };
    static const std::array<float, 10> plate   { 0.006f, 0.010f, 0.016f, 0.024f, 0.035f, 0.047f, 0.061f, 0.079f, 0.101f, 0.129f };

    switch (type)
    {
        case ReverbType::earlyHall: return hall;
        case ReverbType::earlyRandom: return random;
        case ReverbType::earlyReverse: return reverse;
        case ReverbType::earlyPlate: return plate;
        case ReverbType::reverbHall:
        case ReverbType::reverbRoom:
        case ReverbType::reverbVocal:
        case ReverbType::reverbPlate:
        case ReverbType::delay:
        case ReverbType::echo:
        case ReverbType::reverbPlusDelay:
        case ReverbType::reverbIntoDelay:
        case ReverbType::delayIntoReverb:
            return hall;
    }

    return hall;
}
} // namespace

void ReverbDelayStage::prepare (double sampleRate, int maxBlockSize)
{
    fs = sampleRate > 0.0 ? sampleRate : 44100.0;
    scratchSamples = juce::jmax (maxBlockSize, 16384);
    delayLine.prepare (2, static_cast<int> (fs * 1.0));
    preDelayLine.prepare (2, static_cast<int> (fs * 0.45));
    earlyLine.prepare (2, static_cast<int> (fs * 0.45));
    tempA.setSize (2, scratchSamples, false, true, true);
    tempB.setSize (2, scratchSamples, false, true, true);
    tempC.setSize (2, scratchSamples, false, true, true);
    outputGain.setCurrentAndTarget (1.0f);
    outputGain.reset (fs, 10.0);
    reset();
}

void ReverbDelayStage::reset()
{
    delayLine.reset();
    preDelayLine.reset();
    earlyLine.reset();
    reverb.reset();
    tempA.clear();
    tempB.clear();
    tempC.clear();
    echoFilter.fill (0.0f);
}

void ReverbDelayStage::copyInput (const juce::AudioBuffer<float>& source, juce::AudioBuffer<float>& dest, int samples) const
{
    dest.clear (0, 0, samples);
    dest.clear (1, 0, samples);

    if (source.getNumChannels() <= 0)
        return;

    dest.copyFrom (0, 0, source, 0, 0, samples);
    if (source.getNumChannels() > 1)
        dest.copyFrom (1, 0, source, 1, 0, samples);
    else
        dest.copyFrom (1, 0, source, 0, 0, samples);
}

void ReverbDelayStage::processDelay (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                     const ReverbDelayParams& params, float maxDelayMs, float mixPercent,
                                     bool crossfeed, bool filteredEcho, int samples)
{
    const auto leftDelaySamples = juce::jlimit (0.1f, maxDelayMs, params.leftDelayMs) * 0.001f * static_cast<float> (fs);
    const auto rightDelaySamples = juce::jlimit (0.1f, maxDelayMs, params.rightDelayMs) * 0.001f * static_cast<float> (fs);
    const auto feedback = percentToUnit (params.feedback) * 0.94f;
    const auto mix = percentToUnit (mixPercent);
    const auto echoCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * 4200.0f / static_cast<float> (fs));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto inL = input.getSample (0, sample);
        const auto inR = input.getSample (1, sample);
        auto delayedL = delayLine.read (0, leftDelaySamples);
        auto delayedR = delayLine.read (1, rightDelaySamples);

        if (filteredEcho)
        {
            echoFilter[0] = (1.0f - echoCoeff) * delayedL + echoCoeff * echoFilter[0];
            echoFilter[1] = (1.0f - echoCoeff) * delayedR + echoCoeff * echoFilter[1];
            delayedL = echoFilter[0];
            delayedR = echoFilter[1];
        }

        applyBalance (params.balance, delayedL, delayedR);

        output.setSample (0, sample, inL * (1.0f - mix) + delayedL * mix);
        output.setSample (1, sample, inR * (1.0f - mix) + delayedR * mix);

        const auto feedbackL = crossfeed ? delayedR : delayedL;
        const auto feedbackR = crossfeed ? delayedL : delayedR;
        delayLine.push (0, inL + feedbackL * feedback);
        delayLine.push (1, inR + feedbackR * feedback);
        delayLine.advance();
    }
}

void ReverbDelayStage::processReverb (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                      const ReverbDelayParams& params, ReverbType type, float mixPercent, int samples)
{
    output.clear (0, 0, samples);
    output.clear (1, 0, samples);

    const auto predelaySamples = juce::jlimit (0.1f, 400.0f, params.preDelayMs) * 0.001f * static_cast<float> (fs);

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto inL = input.getSample (0, sample);
        const auto inR = input.getSample (1, sample);
        const auto predelayedL = preDelayLine.read (0, predelaySamples);
        const auto predelayedR = preDelayLine.read (1, predelaySamples);
        output.setSample (0, sample, predelayedL);
        output.setSample (1, sample, predelayedR);
        preDelayLine.push (0, inL);
        preDelayLine.push (1, inR);
        preDelayLine.advance();
    }

    reverb.setParameters (makeReverbParameters (params, type, mixPercent));
    reverb.processStereo (output.getWritePointer (0), output.getWritePointer (1), samples);
}

void ReverbDelayStage::processEarlyReflections (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                                const ReverbDelayParams& params, ReverbType type, int samples)
{
    const auto& taps = tapsForType (type);
    const auto sizeScale = juce::jlimit (0.1f, 20.0f, params.earlySize);
    const auto liveness = juce::jlimit (0.0f, 10.0f, params.earlyLiveness) / 10.0f;
    const auto predelaySamples = juce::jlimit (0.1f, 400.0f, params.preDelayMs) * 0.001f * static_cast<float> (fs);
    const auto mix = percentToUnit (params.mix);

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto inL = input.getSample (0, sample);
        const auto inR = input.getSample (1, sample);
        float wetL = 0.0f;
        float wetR = 0.0f;

        for (size_t i = 0; i < taps.size(); ++i)
        {
            const auto tapSeconds = taps[i] * sizeScale;
            const auto tapSamples = predelaySamples + tapSeconds * static_cast<float> (fs);
            auto gain = (0.22f + 0.08f * liveness) * std::pow (0.86f + 0.04f * liveness, static_cast<float> (i));
            if (type == ReverbType::earlyReverse)
                gain *= juce::jmap (static_cast<float> (i), 0.0f, static_cast<float> (taps.size() - 1), 0.25f, 1.35f);

            wetL += earlyLine.read (i % 2 == 0 ? 0 : 1, tapSamples) * gain;
            wetR += earlyLine.read (i % 2 == 0 ? 1 : 0, tapSamples * 1.07f) * gain;
        }

        output.setSample (0, sample, inL * (1.0f - mix) + wetL * mix);
        output.setSample (1, sample, inR * (1.0f - mix) + wetR * mix);
        earlyLine.push (0, inL);
        earlyLine.push (1, inR);
        earlyLine.advance();
    }
}

void ReverbDelayStage::process (juce::AudioBuffer<float>& buffer, const ReverbDelayParams& params)
{
    if (! params.enabled)
        return;

    juce::ScopedNoDenormals noDenormals;

    const auto samples = juce::jmin (buffer.getNumSamples(), scratchSamples);
    if (samples <= 0)
        return;

    copyInput (buffer, tempA, samples);
    tempB.clear (0, 0, samples);
    tempB.clear (1, 0, samples);
    tempC.clear (0, 0, samples);
    tempC.clear (1, 0, samples);

    const auto type = params.type;

    if (isReverbAlgorithm (type))
    {
        processReverb (tempA, tempB, params, type, params.mix, samples);
    }
    else if (isEarlyAlgorithm (type))
    {
        processEarlyReflections (tempA, tempB, params, type, samples);
    }
    else if (type == ReverbType::delay)
    {
        processDelay (tempA, tempB, params, 740.0f, params.mix, false, false, samples);
    }
    else if (type == ReverbType::echo)
    {
        processDelay (tempA, tempB, params, 370.0f, params.mix, false, true, samples);
    }
    else if (type == ReverbType::reverbPlusDelay)
    {
        processDelay (tempA, tempB, params, 380.0f, params.delayMix, true, false, samples);
        processReverb (tempA, tempC, params, ReverbType::reverbPlate, params.reverbMix, samples);

        const auto balance = percentToUnit (params.reverbDelayBalance);
        for (int sample = 0; sample < samples; ++sample)
        {
            tempB.setSample (0, sample, tempB.getSample (0, sample) * (1.0f - balance) + tempC.getSample (0, sample) * balance);
            tempB.setSample (1, sample, tempB.getSample (1, sample) * (1.0f - balance) + tempC.getSample (1, sample) * balance);
        }
    }
    else if (type == ReverbType::reverbIntoDelay)
    {
        processReverb (tempA, tempB, params, ReverbType::reverbPlate, params.reverbMix, samples);
        processDelay (tempB, tempC, params, 380.0f, params.delayMix, true, false, samples);
        tempB.copyFrom (0, 0, tempC, 0, 0, samples);
        tempB.copyFrom (1, 0, tempC, 1, 0, samples);
    }
    else if (type == ReverbType::delayIntoReverb)
    {
        processDelay (tempA, tempB, params, 380.0f, params.delayMix, true, false, samples);
        processReverb (tempB, tempC, params, ReverbType::reverbPlate, params.reverbMix, samples);
        tempB.copyFrom (0, 0, tempC, 0, 0, samples);
        tempB.copyFrom (1, 0, tempC, 1, 0, samples);
    }

    outputGain.setTarget (dbToGain (juce::jlimit (-41.0f, 6.0f, params.levelDb)));

    for (int sample = 0; sample < samples; ++sample)
    {
        const auto level = outputGain.getNext();
        buffer.setSample (0, sample, tempB.getSample (0, sample) * level);
        if (buffer.getNumChannels() > 1)
            buffer.setSample (1, sample, tempB.getSample (1, sample) * level);
    }
}
} // namespace se500
