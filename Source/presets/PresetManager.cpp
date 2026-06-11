#include "PresetManager.h"

namespace se500
{
namespace
{
template <typename Enum>
float enumToFloat (Enum value)
{
    return static_cast<float> (static_cast<int> (value));
}

bool isUserProgram (int programNumber)
{
    return programNumber >= 61 && programNumber <= 90;
}
} // namespace

PresetManager::PresetManager()
{
    for (int i = 0; i < static_cast<int> (userPresets.size()); ++i)
        userPresets[static_cast<size_t> (i)] = makeUserPreset (61 + i);

    currentPreset = makeInitialPreset();
}

const Preset& PresetManager::getPreset (int programNumber) const
{
    if (programNumber == 0)
    {
        static const auto initial = makeInitialPreset();
        return initial;
    }

    if (programNumber >= 1 && programNumber <= 60)
        return getFactoryPresets()[static_cast<size_t> (programNumber - 1)];

    if (isUserProgram (programNumber))
        return userPresets[static_cast<size_t> (programNumber - 61)];

    static const auto fallback = makeInitialPreset();
    return fallback;
}

const Preset& PresetManager::getCurrentPreset() const
{
    return currentPreset;
}

void PresetManager::setParam (juce::AudioProcessorValueTreeState& state, const char* id, float value)
{
    if (auto* parameter = state.getParameter (id))
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (value));
}

float PresetManager::getParam (const juce::AudioProcessorValueTreeState& state, const char* id, float fallback)
{
    if (auto* value = state.getRawParameterValue (id))
        return value->load();

    return fallback;
}

void PresetManager::applyPresetToState (int programNumber, juce::AudioProcessorValueTreeState& state)
{
    const auto& preset = getPreset (juce::jlimit (0, 90, programNumber));
    currentPreset = preset;
    currentProgram = preset.programNumber;

    setParam (state, ParamIDs::program, static_cast<float> (currentProgram));
    setParam (state, ParamIDs::compOn, preset.stages.compOn ? 1.0f : 0.0f);
    setParam (state, ParamIDs::distOn, preset.stages.distOn ? 1.0f : 0.0f);
    setParam (state, ParamIDs::eqOn, preset.stages.eqOn ? 1.0f : 0.0f);
    setParam (state, ParamIDs::modOn, preset.stages.modOn ? 1.0f : 0.0f);
    setParam (state, ParamIDs::revOn, preset.stages.revOn ? 1.0f : 0.0f);
    setParam (state, ParamIDs::revBeforeMod, preset.stages.revBeforeMod ? 1.0f : 0.0f);

    setParam (state, ParamIDs::compThreshold, preset.comp.thresholdDb);
    setParam (state, ParamIDs::compRatio, static_cast<float> (preset.comp.ratioIndex));
    setParam (state, ParamIDs::compAttack, preset.comp.attackMs);
    setParam (state, ParamIDs::compLevel, preset.comp.levelDb);

    setParam (state, ParamIDs::distDrive, preset.dist.drive);
    setParam (state, ParamIDs::distGate, preset.dist.gateDb);
    setParam (state, ParamIDs::distLpf, preset.dist.lpfHz);
    setParam (state, ParamIDs::distLpfThru, preset.dist.lpfThru ? 1.0f : 0.0f);
    setParam (state, ParamIDs::distLevel, preset.dist.levelDb);

    setParam (state, ParamIDs::eqLowGain, preset.eq.lowGainDb);
    setParam (state, ParamIDs::eqMidGain, preset.eq.midGainDb);
    setParam (state, ParamIDs::eqMidFreq, preset.eq.midFreqHz);
    setParam (state, ParamIDs::eqHighGain, preset.eq.highGainDb);
    setParam (state, ParamIDs::eqLevel, preset.eq.levelDb);

    setParam (state, ParamIDs::modType, enumToFloat (preset.mod.type));
    setParam (state, ParamIDs::modSpeed, preset.mod.speedHz);
    setParam (state, ParamIDs::modPmd, preset.mod.pmd);
    setParam (state, ParamIDs::modAmd, preset.mod.amd);
    setParam (state, ParamIDs::modDepth, preset.mod.depth);
    setParam (state, ParamIDs::modDelay, preset.mod.delayMs);
    setParam (state, ParamIDs::modFeedback, preset.mod.feedback);
    setParam (state, ParamIDs::modMix, preset.mod.mix);
    setParam (state, ParamIDs::modPhase, preset.mod.phase);
    setParam (state, ParamIDs::modLevel, preset.mod.levelDb);

    setParam (state, ParamIDs::revType, enumToFloat (preset.rev.type));
    setParam (state, ParamIDs::revTime, preset.rev.reverbTimeSec);
    setParam (state, ParamIDs::revHf, preset.rev.hf);
    setParam (state, ParamIDs::revPreDelay, preset.rev.preDelayMs);
    setParam (state, ParamIDs::earlySize, preset.rev.earlySize);
    setParam (state, ParamIDs::earlyLiveness, preset.rev.earlyLiveness);
    setParam (state, ParamIDs::delayLeft, preset.rev.leftDelayMs);
    setParam (state, ParamIDs::delayRight, preset.rev.rightDelayMs);
    setParam (state, ParamIDs::delayFeedback, preset.rev.feedback);
    setParam (state, ParamIDs::delayBalance, preset.rev.balance);
    setParam (state, ParamIDs::revDelayBalance, preset.rev.reverbDelayBalance);
    setParam (state, ParamIDs::delayMix, preset.rev.delayMix);
    setParam (state, ParamIDs::reverbMix, preset.rev.reverbMix);
    setParam (state, ParamIDs::revMix, preset.rev.mix);
    setParam (state, ParamIDs::revLevel, preset.rev.levelDb);

    setParam (state, ParamIDs::ctrl1Target, enumToFloat (preset.ctrl1.target));
    setParam (state, ParamIDs::ctrl1Min, preset.ctrl1.minValue);
    setParam (state, ParamIDs::ctrl1Max, preset.ctrl1.maxValue);
    setParam (state, ParamIDs::ctrl2Target, enumToFloat (preset.ctrl2.target));
    setParam (state, ParamIDs::ctrl2Min, preset.ctrl2.minValue);
    setParam (state, ParamIDs::ctrl2Max, preset.ctrl2.maxValue);
}

void PresetManager::captureCurrentAsUserSlot (int programNumber, const juce::AudioProcessorValueTreeState& state)
{
    if (! isUserProgram (programNumber))
        return;

    auto& preset = userPresets[static_cast<size_t> (programNumber - 61)];
    preset.programNumber = programNumber;
    preset.name = "User " + juce::String (programNumber);
    preset.exactManualValues = false;
    preset.transcriptionStatus = "Captured user RAM slot.";

    preset.stages.compOn = getParam (state, ParamIDs::compOn, 0.0f) > 0.5f;
    preset.stages.distOn = getParam (state, ParamIDs::distOn, 0.0f) > 0.5f;
    preset.stages.eqOn = getParam (state, ParamIDs::eqOn, 0.0f) > 0.5f;
    preset.stages.modOn = getParam (state, ParamIDs::modOn, 0.0f) > 0.5f;
    preset.stages.revOn = getParam (state, ParamIDs::revOn, 0.0f) > 0.5f;
    preset.stages.revBeforeMod = getParam (state, ParamIDs::revBeforeMod, 0.0f) > 0.5f;

    preset.comp.thresholdDb = getParam (state, ParamIDs::compThreshold, preset.comp.thresholdDb);
    preset.comp.ratioIndex = juce::roundToInt (getParam (state, ParamIDs::compRatio, 0.0f));
    preset.comp.attackMs = getParam (state, ParamIDs::compAttack, preset.comp.attackMs);
    preset.comp.levelDb = getParam (state, ParamIDs::compLevel, preset.comp.levelDb);

    preset.dist.drive = getParam (state, ParamIDs::distDrive, preset.dist.drive);
    preset.dist.gateDb = getParam (state, ParamIDs::distGate, preset.dist.gateDb);
    preset.dist.lpfHz = getParam (state, ParamIDs::distLpf, preset.dist.lpfHz);
    preset.dist.lpfThru = getParam (state, ParamIDs::distLpfThru, 0.0f) > 0.5f;
    preset.dist.levelDb = getParam (state, ParamIDs::distLevel, preset.dist.levelDb);

    preset.eq.lowGainDb = getParam (state, ParamIDs::eqLowGain, preset.eq.lowGainDb);
    preset.eq.midGainDb = getParam (state, ParamIDs::eqMidGain, preset.eq.midGainDb);
    preset.eq.midFreqHz = getParam (state, ParamIDs::eqMidFreq, preset.eq.midFreqHz);
    preset.eq.highGainDb = getParam (state, ParamIDs::eqHighGain, preset.eq.highGainDb);
    preset.eq.levelDb = getParam (state, ParamIDs::eqLevel, preset.eq.levelDb);

    preset.mod.type = static_cast<ModType> (juce::roundToInt (getParam (state, ParamIDs::modType, 0.0f)));
    preset.mod.speedHz = getParam (state, ParamIDs::modSpeed, preset.mod.speedHz);
    preset.mod.pmd = getParam (state, ParamIDs::modPmd, preset.mod.pmd);
    preset.mod.amd = getParam (state, ParamIDs::modAmd, preset.mod.amd);
    preset.mod.depth = getParam (state, ParamIDs::modDepth, preset.mod.depth);
    preset.mod.delayMs = getParam (state, ParamIDs::modDelay, preset.mod.delayMs);
    preset.mod.feedback = getParam (state, ParamIDs::modFeedback, preset.mod.feedback);
    preset.mod.mix = getParam (state, ParamIDs::modMix, preset.mod.mix);
    preset.mod.phase = getParam (state, ParamIDs::modPhase, preset.mod.phase);
    preset.mod.levelDb = getParam (state, ParamIDs::modLevel, preset.mod.levelDb);

    preset.rev.type = static_cast<ReverbType> (juce::roundToInt (getParam (state, ParamIDs::revType, 0.0f)));
    preset.rev.reverbTimeSec = getParam (state, ParamIDs::revTime, preset.rev.reverbTimeSec);
    preset.rev.hf = getParam (state, ParamIDs::revHf, preset.rev.hf);
    preset.rev.preDelayMs = getParam (state, ParamIDs::revPreDelay, preset.rev.preDelayMs);
    preset.rev.earlySize = getParam (state, ParamIDs::earlySize, preset.rev.earlySize);
    preset.rev.earlyLiveness = getParam (state, ParamIDs::earlyLiveness, preset.rev.earlyLiveness);
    preset.rev.leftDelayMs = getParam (state, ParamIDs::delayLeft, preset.rev.leftDelayMs);
    preset.rev.rightDelayMs = getParam (state, ParamIDs::delayRight, preset.rev.rightDelayMs);
    preset.rev.feedback = getParam (state, ParamIDs::delayFeedback, preset.rev.feedback);
    preset.rev.balance = getParam (state, ParamIDs::delayBalance, preset.rev.balance);
    preset.rev.reverbDelayBalance = getParam (state, ParamIDs::revDelayBalance, preset.rev.reverbDelayBalance);
    preset.rev.delayMix = getParam (state, ParamIDs::delayMix, preset.rev.delayMix);
    preset.rev.reverbMix = getParam (state, ParamIDs::reverbMix, preset.rev.reverbMix);
    preset.rev.mix = getParam (state, ParamIDs::revMix, preset.rev.mix);
    preset.rev.levelDb = getParam (state, ParamIDs::revLevel, preset.rev.levelDb);

    currentProgram = programNumber;
    currentPreset = preset;
}

juce::var PresetManager::presetToVar (const Preset& preset)
{
    auto* object = new juce::DynamicObject();
    object->setProperty ("program", preset.programNumber);
    object->setProperty ("name", preset.name);
    object->setProperty ("compOn", preset.stages.compOn);
    object->setProperty ("distOn", preset.stages.distOn);
    object->setProperty ("eqOn", preset.stages.eqOn);
    object->setProperty ("modOn", preset.stages.modOn);
    object->setProperty ("revOn", preset.stages.revOn);
    object->setProperty ("revBeforeMod", preset.stages.revBeforeMod);
    object->setProperty ("compThreshold", preset.comp.thresholdDb);
    object->setProperty ("compRatio", preset.comp.ratioIndex);
    object->setProperty ("compAttack", preset.comp.attackMs);
    object->setProperty ("compLevel", preset.comp.levelDb);
    object->setProperty ("distDrive", preset.dist.drive);
    object->setProperty ("eqLowGain", preset.eq.lowGainDb);
    object->setProperty ("eqMidGain", preset.eq.midGainDb);
    object->setProperty ("eqMidFreq", preset.eq.midFreqHz);
    object->setProperty ("eqHighGain", preset.eq.highGainDb);
    object->setProperty ("modType", static_cast<int> (preset.mod.type));
    object->setProperty ("modSpeed", preset.mod.speedHz);
    object->setProperty ("modDepth", preset.mod.depth);
    object->setProperty ("modMix", preset.mod.mix);
    object->setProperty ("revType", static_cast<int> (preset.rev.type));
    object->setProperty ("revTime", preset.rev.reverbTimeSec);
    object->setProperty ("delayLeft", preset.rev.leftDelayMs);
    object->setProperty ("delayRight", preset.rev.rightDelayMs);
    object->setProperty ("delayFeedback", preset.rev.feedback);
    object->setProperty ("revMix", preset.rev.mix);
    return juce::var (object);
}

bool PresetManager::varToPreset (const juce::var& data, Preset& preset)
{
    if (! data.isObject())
        return false;

    auto* object = data.getDynamicObject();
    preset.programNumber = juce::jlimit (61, 90, static_cast<int> (object->getProperty ("program")));
    preset.name = object->getProperty ("name").toString();
    if (preset.name.isEmpty())
        preset.name = "User " + juce::String (preset.programNumber);

    preset.stages.compOn = static_cast<bool> (object->getProperty ("compOn"));
    preset.stages.distOn = static_cast<bool> (object->getProperty ("distOn"));
    preset.stages.eqOn = static_cast<bool> (object->getProperty ("eqOn"));
    preset.stages.modOn = static_cast<bool> (object->getProperty ("modOn"));
    preset.stages.revOn = static_cast<bool> (object->getProperty ("revOn"));
    preset.stages.revBeforeMod = static_cast<bool> (object->getProperty ("revBeforeMod"));
    preset.comp.thresholdDb = static_cast<float> (object->getProperty ("compThreshold"));
    preset.comp.ratioIndex = static_cast<int> (object->getProperty ("compRatio"));
    preset.comp.attackMs = static_cast<float> (object->getProperty ("compAttack"));
    preset.comp.levelDb = static_cast<float> (object->getProperty ("compLevel"));
    preset.dist.drive = static_cast<float> (object->getProperty ("distDrive"));
    preset.eq.lowGainDb = static_cast<float> (object->getProperty ("eqLowGain"));
    preset.eq.midGainDb = static_cast<float> (object->getProperty ("eqMidGain"));
    preset.eq.midFreqHz = static_cast<float> (object->getProperty ("eqMidFreq"));
    preset.eq.highGainDb = static_cast<float> (object->getProperty ("eqHighGain"));
    preset.mod.type = static_cast<ModType> (static_cast<int> (object->getProperty ("modType")));
    preset.mod.speedHz = static_cast<float> (object->getProperty ("modSpeed"));
    preset.mod.depth = static_cast<float> (object->getProperty ("modDepth"));
    preset.mod.mix = static_cast<float> (object->getProperty ("modMix"));
    preset.rev.type = static_cast<ReverbType> (static_cast<int> (object->getProperty ("revType")));
    preset.rev.reverbTimeSec = static_cast<float> (object->getProperty ("revTime"));
    preset.rev.leftDelayMs = static_cast<float> (object->getProperty ("delayLeft"));
    preset.rev.rightDelayMs = static_cast<float> (object->getProperty ("delayRight"));
    preset.rev.feedback = static_cast<float> (object->getProperty ("delayFeedback"));
    preset.rev.mix = static_cast<float> (object->getProperty ("revMix"));
    preset.transcriptionStatus = "Imported user RAM slot.";
    return true;
}

juce::String PresetManager::exportUserBankToJson() const
{
    juce::Array<juce::var> slots;
    for (const auto& preset : userPresets)
        slots.add (presetToVar (preset));

    auto* root = new juce::DynamicObject();
    root->setProperty ("format", "Simul-Effect 500 User Bank");
    root->setProperty ("version", 1);
    root->setProperty ("slots", juce::var (slots));
    return juce::JSON::toString (juce::var (root), true);
}

bool PresetManager::importUserBankFromJson (const juce::String& json)
{
    const auto root = juce::JSON::parse (json);
    if (! root.isObject())
        return false;

    const auto slots = root.getProperty ("slots", {});
    if (! slots.isArray())
        return false;

    for (const auto& slot : *slots.getArray())
    {
        Preset imported;
        if (varToPreset (slot, imported) && isUserProgram (imported.programNumber))
            userPresets[static_cast<size_t> (imported.programNumber - 61)] = imported;
    }

    return true;
}

juce::ValueTree PresetManager::saveUserBankToTree() const
{
    juce::ValueTree tree ("UserBank");
    tree.setProperty ("json", exportUserBankToJson(), nullptr);
    return tree;
}

void PresetManager::restoreUserBankFromTree (const juce::ValueTree& tree)
{
    if (tree.hasType ("UserBank"))
        importUserBankFromJson (tree.getProperty ("json").toString());
}

} // namespace se500
