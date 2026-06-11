#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace se500;

namespace
{
std::unique_ptr<juce::AudioParameterFloat> floatParam (const char* id, const juce::String& name,
                                                       float min, float max, float step, float defaultValue,
                                                       float skew = 1.0f)
{
    juce::NormalisableRange<float> range (min, max, step, skew);
    return std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { id, 1 }, name, range, defaultValue);
}

std::unique_ptr<juce::AudioParameterBool> boolParam (const char* id, const juce::String& name, bool defaultValue)
{
    return std::make_unique<juce::AudioParameterBool> (juce::ParameterID { id, 1 }, name, defaultValue);
}

std::unique_ptr<juce::AudioParameterChoice> choiceParam (const char* id, const juce::String& name,
                                                         const juce::StringArray& choices, int defaultIndex)
{
    return std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { id, 1 }, name, choices, defaultIndex);
}

std::unique_ptr<juce::AudioParameterInt> intParam (const char* id, const juce::String& name,
                                                   int min, int max, int defaultValue)
{
    return std::make_unique<juce::AudioParameterInt> (juce::ParameterID { id, 1 }, name, min, max, defaultValue);
}

const char* targetToParameterID (int targetIndex)
{
    switch (static_cast<ControllerTarget> (targetIndex))
    {
        case ControllerTarget::volume: return ParamIDs::outputGain;
        case ControllerTarget::compLevel: return ParamIDs::compLevel;
        case ControllerTarget::distDrive: return ParamIDs::distDrive;
        case ControllerTarget::eqMidGain: return ParamIDs::eqMidGain;
        case ControllerTarget::modMix: return ParamIDs::modMix;
        case ControllerTarget::modSpeed: return ParamIDs::modSpeed;
        case ControllerTarget::revMix: return ParamIDs::revMix;
        case ControllerTarget::delayFeedback: return ParamIDs::delayFeedback;
        case ControllerTarget::reverbTime: return ParamIDs::revTime;
        case ControllerTarget::none:
        default: return nullptr;
    }
}
} // namespace

SimulEffect500AudioProcessor::SimulEffect500AudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    loadProgram (40);
}

juce::AudioProcessorValueTreeState::ParameterLayout SimulEffect500AudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (intParam (ParamIDs::program, "Program", 0, 90, 40));
    params.push_back (boolParam (ParamIDs::bypass, "Bypass", false));
    params.push_back (floatParam (ParamIDs::inputGain, "Input Gain", -24.0f, 24.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::outputGain, "Output Gain", -24.0f, 24.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::dryWet, "Dry/Wet", 0.0f, 100.0f, 0.1f, 100.0f));
    params.push_back (boolParam (ParamIDs::monoFrontEnd, "Mono Front End", true));
    params.push_back (boolParam (ParamIDs::authentic441, "Authentic 44.1k", false));
    params.push_back (boolParam (ParamIDs::sixteenBit, "16-bit Conversion", false));
    params.push_back (boolParam (ParamIDs::vintageNoise, "Vintage Noise", false));
    params.push_back (boolParam (ParamIDs::vintageBypass, "Vintage Bypass Colour", false));

    params.push_back (boolParam (ParamIDs::compOn, "COMP On", true));
    params.push_back (boolParam (ParamIDs::distOn, "DIST On", false));
    params.push_back (boolParam (ParamIDs::eqOn, "EQ On", true));
    params.push_back (boolParam (ParamIDs::modOn, "MOD On", true));
    params.push_back (boolParam (ParamIDs::revOn, "REV On", true));
    params.push_back (boolParam (ParamIDs::revBeforeMod, "REV Before MOD", true));

    params.push_back (floatParam (ParamIDs::compThreshold, "Comp THR", -60.0f, 0.0f, 0.1f, -40.0f));
    params.push_back (choiceParam (ParamIDs::compRatio, "Comp RAT", { "1/2", "1/4", "1/8", "1/inf" }, 0));
    params.push_back (floatParam (ParamIDs::compAttack, "Comp ATK", 1.0f, 20.0f, 0.1f, 1.1f, 0.55f));
    params.push_back (floatParam (ParamIDs::compLevel, "Comp LVL", -41.0f, 24.0f, 0.1f, 15.0f));

    params.push_back (floatParam (ParamIDs::distDrive, "Dist DST", 0.0f, 100.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::distGate, "Dist TRG", -80.0f, -30.0f, 0.1f, -80.0f));
    params.push_back (floatParam (ParamIDs::distLpf, "Dist LPF", 400.0f, 16000.0f, 1.0f, 16000.0f, 0.4f));
    params.push_back (boolParam (ParamIDs::distLpfThru, "Dist LPF Thru", true));
    params.push_back (floatParam (ParamIDs::distLevel, "Dist LVL", -41.0f, 6.0f, 0.1f, 0.0f));

    params.push_back (floatParam (ParamIDs::eqLowGain, "EQ LoG", -15.0f, 15.0f, 0.1f, 1.0f));
    params.push_back (floatParam (ParamIDs::eqMidGain, "EQ MiG", -15.0f, 15.0f, 0.1f, -5.0f));
    params.push_back (floatParam (ParamIDs::eqMidFreq, "EQ MiF", 400.0f, 6300.0f, 1.0f, 1000.0f, 0.45f));
    params.push_back (floatParam (ParamIDs::eqHighGain, "EQ HiG", -15.0f, 15.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::eqLevel, "EQ LVL", -41.0f, 6.0f, 0.1f, 0.0f));

    params.push_back (choiceParam (ParamIDs::modType, "MOD Type", getModTypeNames(), static_cast<int> (ModType::symphonic)));
    params.push_back (floatParam (ParamIDs::modSpeed, "MOD Speed", 0.1f, 20.0f, 0.01f, 1.6f, 0.45f));
    params.push_back (floatParam (ParamIDs::modPmd, "MOD PMD", 0.0f, 100.0f, 0.1f, 60.0f));
    params.push_back (floatParam (ParamIDs::modAmd, "MOD AMD", 0.0f, 100.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::modDepth, "MOD DEP", 0.0f, 100.0f, 0.1f, 75.0f));
    params.push_back (floatParam (ParamIDs::modDelay, "MOD DLY", 0.2f, 15.0f, 0.01f, 11.0f, 0.5f));
    params.push_back (floatParam (ParamIDs::modFeedback, "MOD FB", 0.0f, 100.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::modMix, "MOD MIX", 0.0f, 100.0f, 0.1f, 55.0f));
    params.push_back (floatParam (ParamIDs::modPhase, "MOD PH", -8.0f, 8.0f, 0.1f, 0.0f));
    params.push_back (floatParam (ParamIDs::modLevel, "MOD LVL", -41.0f, 6.0f, 0.1f, 5.0f));

    params.push_back (choiceParam (ParamIDs::revType, "REV Type", getReverbTypeNames(), static_cast<int> (ReverbType::delayIntoReverb)));
    params.push_back (floatParam (ParamIDs::revTime, "REV RVT", 0.3f, 40.0f, 0.01f, 3.4f, 0.45f));
    params.push_back (floatParam (ParamIDs::revHf, "REV HF", 1.0f, 10.0f, 0.1f, 5.0f));
    params.push_back (floatParam (ParamIDs::revPreDelay, "REV DLY", 0.1f, 400.0f, 0.1f, 0.1f, 0.35f));
    params.push_back (floatParam (ParamIDs::earlySize, "ER RSZ", 0.1f, 20.0f, 0.1f, 2.0f, 0.5f));
    params.push_back (floatParam (ParamIDs::earlyLiveness, "ER LIV", 0.0f, 10.0f, 0.1f, 5.0f));
    params.push_back (floatParam (ParamIDs::delayLeft, "Delay L-DLY", 0.1f, 740.0f, 0.1f, 250.0f, 0.45f));
    params.push_back (floatParam (ParamIDs::delayRight, "Delay R-DLY", 0.1f, 740.0f, 0.1f, 380.0f, 0.45f));
    params.push_back (floatParam (ParamIDs::delayFeedback, "Delay FB", 0.0f, 100.0f, 0.1f, 72.0f));
    params.push_back (floatParam (ParamIDs::delayBalance, "Delay L/R", 0.0f, 100.0f, 0.1f, 50.0f));
    params.push_back (floatParam (ParamIDs::revDelayBalance, "R/D Balance", 0.0f, 100.0f, 0.1f, 50.0f));
    params.push_back (floatParam (ParamIDs::delayMix, "Delay DMX", 0.0f, 100.0f, 0.1f, 70.0f));
    params.push_back (floatParam (ParamIDs::reverbMix, "Reverb RMX", 0.0f, 100.0f, 0.1f, 100.0f));
    params.push_back (floatParam (ParamIDs::revMix, "REV MIX", 0.0f, 100.0f, 0.1f, 100.0f));
    params.push_back (floatParam (ParamIDs::revLevel, "REV LVL", -41.0f, 6.0f, 0.1f, 0.0f));

    params.push_back (intParam (ParamIDs::ctrl1Source, "CTRL1 Source CC", 0, 127, 7));
    params.push_back (intParam (ParamIDs::ctrl2Source, "CTRL2 Source CC", 0, 127, 1));
    params.push_back (choiceParam (ParamIDs::ctrl1Target, "CTRL1 Target", getControllerTargetNames(), static_cast<int> (ControllerTarget::volume)));
    params.push_back (choiceParam (ParamIDs::ctrl2Target, "CTRL2 Target", getControllerTargetNames(), static_cast<int> (ControllerTarget::modMix)));
    params.push_back (floatParam (ParamIDs::ctrl1Min, "CTRL1 Min", 0.0f, 1.0f, 0.001f, 0.0f));
    params.push_back (floatParam (ParamIDs::ctrl1Max, "CTRL1 Max", 0.0f, 1.0f, 0.001f, 1.0f));
    params.push_back (floatParam (ParamIDs::ctrl2Min, "CTRL2 Min", 0.0f, 1.0f, 0.001f, 0.0f));
    params.push_back (floatParam (ParamIDs::ctrl2Max, "CTRL2 Max", 0.0f, 1.0f, 0.001f, 1.0f));

    return { params.begin(), params.end() };
}

void SimulEffect500AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const auto preparedBlockSize = juce::jmax (samplesPerBlock, 16384);
    dryBuffer.setSize (2, preparedBlockSize, false, true, true);
    vintageIO.prepare (sampleRate, preparedBlockSize);
    compressor.prepare (sampleRate, preparedBlockSize);
    distortion.prepare (sampleRate, preparedBlockSize);
    eq.prepare (sampleRate, preparedBlockSize);
    modulation.prepare (sampleRate, preparedBlockSize);
    reverbDelay.prepare (sampleRate, preparedBlockSize);
    setLatencySamples (0);
}

void SimulEffect500AudioProcessor::releaseResources()
{
    dryBuffer.setSize (0, 0);
}

bool SimulEffect500AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();
    return (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo())
           && (output == juce::AudioChannelSet::stereo() || output == juce::AudioChannelSet::mono());
}

float SimulEffect500AudioProcessor::getFloat (const char* id, float fallback) const
{
    if (auto* value = parameters.getRawParameterValue (id))
        return value->load();
    return fallback;
}

bool SimulEffect500AudioProcessor::getBool (const char* id, bool fallback) const
{
    return getFloat (id, fallback ? 1.0f : 0.0f) > 0.5f;
}

int SimulEffect500AudioProcessor::getInt (const char* id, int fallback) const
{
    return juce::roundToInt (getFloat (id, static_cast<float> (fallback)));
}

VintageIOParams SimulEffect500AudioProcessor::readVintageParams() const
{
    VintageIOParams params;
    params.inputGainDb = getFloat (ParamIDs::inputGain);
    params.outputGainDb = getFloat (ParamIDs::outputGain);
    params.authentic441 = getBool (ParamIDs::authentic441);
    params.quantize16Bit = getBool (ParamIDs::sixteenBit);
    params.vintageNoise = getBool (ParamIDs::vintageNoise);
    params.vintageBypassColour = getBool (ParamIDs::vintageBypass);
    return params;
}

CompressorParams SimulEffect500AudioProcessor::readCompressorParams() const
{
    return { getBool (ParamIDs::compOn), getFloat (ParamIDs::compThreshold), getInt (ParamIDs::compRatio),
             getFloat (ParamIDs::compAttack), getFloat (ParamIDs::compLevel) };
}

DistortionParams SimulEffect500AudioProcessor::readDistortionParams() const
{
    return { getBool (ParamIDs::distOn), getFloat (ParamIDs::distDrive), getFloat (ParamIDs::distGate),
             getFloat (ParamIDs::distLpf), getBool (ParamIDs::distLpfThru), getFloat (ParamIDs::distLevel) };
}

EQParams SimulEffect500AudioProcessor::readEQParams() const
{
    return { getBool (ParamIDs::eqOn), getFloat (ParamIDs::eqLowGain), getFloat (ParamIDs::eqMidGain),
             getFloat (ParamIDs::eqMidFreq), getFloat (ParamIDs::eqHighGain), getFloat (ParamIDs::eqLevel) };
}

ModulationParams SimulEffect500AudioProcessor::readModulationParams() const
{
    ModulationParams params;
    params.enabled = getBool (ParamIDs::modOn);
    params.type = static_cast<ModType> (getInt (ParamIDs::modType));
    params.speedHz = getFloat (ParamIDs::modSpeed);
    params.pmd = getFloat (ParamIDs::modPmd);
    params.amd = getFloat (ParamIDs::modAmd);
    params.depth = getFloat (ParamIDs::modDepth);
    params.delayMs = getFloat (ParamIDs::modDelay);
    params.feedback = getFloat (ParamIDs::modFeedback);
    params.mix = getFloat (ParamIDs::modMix);
    params.phase = getFloat (ParamIDs::modPhase);
    params.levelDb = getFloat (ParamIDs::modLevel);
    return params;
}

ReverbDelayParams SimulEffect500AudioProcessor::readReverbDelayParams() const
{
    ReverbDelayParams params;
    params.enabled = getBool (ParamIDs::revOn);
    params.type = static_cast<ReverbType> (getInt (ParamIDs::revType));
    params.reverbTimeSec = getFloat (ParamIDs::revTime);
    params.hf = getFloat (ParamIDs::revHf);
    params.preDelayMs = getFloat (ParamIDs::revPreDelay);
    params.earlySize = getFloat (ParamIDs::earlySize);
    params.earlyLiveness = getFloat (ParamIDs::earlyLiveness);
    params.leftDelayMs = getFloat (ParamIDs::delayLeft);
    params.rightDelayMs = getFloat (ParamIDs::delayRight);
    params.feedback = getFloat (ParamIDs::delayFeedback);
    params.balance = getFloat (ParamIDs::delayBalance);
    params.reverbDelayBalance = getFloat (ParamIDs::revDelayBalance);
    params.delayMix = getFloat (ParamIDs::delayMix);
    params.reverbMix = getFloat (ParamIDs::reverbMix);
    params.mix = getFloat (ParamIDs::revMix);
    params.levelDb = getFloat (ParamIDs::revLevel);
    return params;
}

void SimulEffect500AudioProcessor::enforceStereoBuffer (juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumChannels() > 1 && getTotalNumInputChannels() == 1)
        buffer.copyFrom (1, 0, buffer, 0, 0, buffer.getNumSamples());

    for (int channel = getTotalNumInputChannels(); channel < getTotalNumOutputChannels(); ++channel)
        if (channel > 1)
            buffer.clear (channel, 0, buffer.getNumSamples());
}

void SimulEffect500AudioProcessor::applyMonoFrontEnd (juce::AudioBuffer<float>& buffer)
{
    if (! getBool (ParamIDs::monoFrontEnd) || buffer.getNumChannels() < 2)
        return;

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto mono = 0.5f * (buffer.getSample (0, sample) + buffer.getSample (1, sample));
        buffer.setSample (0, sample, mono);
        buffer.setSample (1, sample, mono);
    }
}

void SimulEffect500AudioProcessor::handleMidi (juce::MidiBuffer& midi)
{
    for (const auto metadata : midi)
    {
        const auto message = metadata.getMessage();
        if (message.isProgramChange())
        {
            loadProgram (juce::jlimit (1, 90, message.getProgramChangeNumber() + 1));
        }
        else if (message.isController())
        {
            applyController (message.getControllerNumber(), static_cast<float> (message.getControllerValue()) / 127.0f);
        }
    }
}

void SimulEffect500AudioProcessor::applyController (int controllerNumber, float value01)
{
    if (controllerNumber == getInt (ParamIDs::ctrl1Source, 7))
        applyControllerToTarget (getInt (ParamIDs::ctrl1Target), getFloat (ParamIDs::ctrl1Min), getFloat (ParamIDs::ctrl1Max), value01);

    if (controllerNumber == getInt (ParamIDs::ctrl2Source, 1))
        applyControllerToTarget (getInt (ParamIDs::ctrl2Target), getFloat (ParamIDs::ctrl2Min), getFloat (ParamIDs::ctrl2Max), value01);
}

void SimulEffect500AudioProcessor::applyControllerToTarget (int targetIndex, float minNorm, float maxNorm, float value01)
{
    if (const auto* id = targetToParameterID (targetIndex))
    {
        if (auto* parameter = parameters.getParameter (id))
        {
            const auto normalised = juce::jlimit (0.0f, 1.0f, juce::jmap (value01, minNorm, maxNorm));
            parameter->setValueNotifyingHost (normalised);
        }
    }
}

void SimulEffect500AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    enforceStereoBuffer (buffer);
    handleMidi (midi);

    const auto programParam = getInt (ParamIDs::program, lastProgramValue);
    if (programParam != lastProgramValue)
        loadProgram (programParam);

    const auto ioParams = readVintageParams();

    if (getBool (ParamIDs::bypass))
    {
        vintageIO.processBypassColour (buffer, ioParams);
        return;
    }

    vintageIO.processInput (buffer, ioParams);

    const auto channels = juce::jmin (2, buffer.getNumChannels());
    dryBuffer.clear (0, 0, buffer.getNumSamples());
    dryBuffer.clear (1, 0, buffer.getNumSamples());
    for (int channel = 0; channel < channels; ++channel)
        dryBuffer.copyFrom (channel, 0, buffer, channel, 0, buffer.getNumSamples());

    applyMonoFrontEnd (buffer);
    compressor.process (buffer, readCompressorParams());
    distortion.process (buffer, readDistortionParams());
    eq.process (buffer, readEQParams());

    if (getBool (ParamIDs::revBeforeMod))
    {
        reverbDelay.process (buffer, readReverbDelayParams());
        modulation.process (buffer, readModulationParams());
    }
    else
    {
        modulation.process (buffer, readModulationParams());
        reverbDelay.process (buffer, readReverbDelayParams());
    }

    const auto wet = percentToUnit (getFloat (ParamIDs::dryWet, 100.0f));
    for (int channel = 0; channel < channels; ++channel)
    {
        auto* data = buffer.getWritePointer (channel);
        const auto* dry = dryBuffer.getReadPointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            data[sample] = dry[sample] * (1.0f - wet) + data[sample] * wet;
    }

    vintageIO.processOutput (buffer, ioParams);
}

void SimulEffect500AudioProcessor::processBlock (juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (buffer, midi);
    jassertfalse;
}

juce::AudioProcessorEditor* SimulEffect500AudioProcessor::createEditor()
{
    return new SimulEffect500AudioProcessorEditor (*this);
}

int SimulEffect500AudioProcessor::getCurrentProgram()
{
    return getInt (ParamIDs::program, lastProgramValue);
}

void SimulEffect500AudioProcessor::setCurrentProgram (int index)
{
    loadProgram (juce::jlimit (0, 90, index));
}

const juce::String SimulEffect500AudioProcessor::getProgramName (int index)
{
    const auto names = getProgramNames();
    if (juce::isPositiveAndBelow (index, names.size()))
        return names[index];
    return {};
}

void SimulEffect500AudioProcessor::loadProgram (int programNumber)
{
    lastProgramValue = juce::jlimit (0, 90, programNumber);
    presetManager.applyPresetToState (lastProgramValue, parameters);
}

void SimulEffect500AudioProcessor::storeCurrentToUserSlot (int programNumber)
{
    presetManager.captureCurrentAsUserSlot (juce::jlimit (61, 90, programNumber), parameters);
}

void SimulEffect500AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    state.addChild (presetManager.saveUserBankToTree(), -1, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void SimulEffect500AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        if (state.isValid())
        {
            if (auto userBank = state.getChildWithName ("UserBank"); userBank.isValid())
            {
                presetManager.restoreUserBankFromTree (userBank);
                state.removeChild (userBank, nullptr);
            }

            parameters.replaceState (state);
            lastProgramValue = getInt (ParamIDs::program, lastProgramValue);
        }
    }
}

juce::AudioProcessorParameter* SimulEffect500AudioProcessor::getBypassParameter() const
{
    return parameters.getParameter (ParamIDs::bypass);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimulEffect500AudioProcessor();
}
