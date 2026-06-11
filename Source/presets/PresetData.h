#pragma once

#include <juce_core/juce_core.h>
#include <array>
#include <vector>

namespace se500
{
namespace ParamIDs
{
inline constexpr const char* program = "program";
inline constexpr const char* bypass = "bypass";
inline constexpr const char* inputGain = "inputGain";
inline constexpr const char* outputGain = "outputGain";
inline constexpr const char* dryWet = "dryWet";
inline constexpr const char* monoFrontEnd = "monoFrontEnd";
inline constexpr const char* authentic441 = "authentic441";
inline constexpr const char* sixteenBit = "sixteenBit";
inline constexpr const char* vintageNoise = "vintageNoise";
inline constexpr const char* vintageBypass = "vintageBypass";

inline constexpr const char* compOn = "compOn";
inline constexpr const char* distOn = "distOn";
inline constexpr const char* eqOn = "eqOn";
inline constexpr const char* modOn = "modOn";
inline constexpr const char* revOn = "revOn";
inline constexpr const char* revBeforeMod = "revBeforeMod";

inline constexpr const char* compThreshold = "compThreshold";
inline constexpr const char* compRatio = "compRatio";
inline constexpr const char* compAttack = "compAttack";
inline constexpr const char* compLevel = "compLevel";

inline constexpr const char* distDrive = "distDrive";
inline constexpr const char* distGate = "distGate";
inline constexpr const char* distLpf = "distLpf";
inline constexpr const char* distLpfThru = "distLpfThru";
inline constexpr const char* distLevel = "distLevel";

inline constexpr const char* eqLowGain = "eqLowGain";
inline constexpr const char* eqMidGain = "eqMidGain";
inline constexpr const char* eqMidFreq = "eqMidFreq";
inline constexpr const char* eqHighGain = "eqHighGain";
inline constexpr const char* eqLevel = "eqLevel";

inline constexpr const char* modType = "modType";
inline constexpr const char* modSpeed = "modSpeed";
inline constexpr const char* modPmd = "modPmd";
inline constexpr const char* modAmd = "modAmd";
inline constexpr const char* modDepth = "modDepth";
inline constexpr const char* modDelay = "modDelay";
inline constexpr const char* modFeedback = "modFeedback";
inline constexpr const char* modMix = "modMix";
inline constexpr const char* modPhase = "modPhase";
inline constexpr const char* modLevel = "modLevel";

inline constexpr const char* revType = "revType";
inline constexpr const char* revTime = "revTime";
inline constexpr const char* revHf = "revHf";
inline constexpr const char* revPreDelay = "revPreDelay";
inline constexpr const char* earlySize = "earlySize";
inline constexpr const char* earlyLiveness = "earlyLiveness";
inline constexpr const char* delayLeft = "delayLeft";
inline constexpr const char* delayRight = "delayRight";
inline constexpr const char* delayFeedback = "delayFeedback";
inline constexpr const char* delayBalance = "delayBalance";
inline constexpr const char* revDelayBalance = "revDelayBalance";
inline constexpr const char* delayMix = "delayMix";
inline constexpr const char* reverbMix = "reverbMix";
inline constexpr const char* revMix = "revMix";
inline constexpr const char* revLevel = "revLevel";

inline constexpr const char* ctrl1Source = "ctrl1Source";
inline constexpr const char* ctrl2Source = "ctrl2Source";
inline constexpr const char* ctrl1Target = "ctrl1Target";
inline constexpr const char* ctrl2Target = "ctrl2Target";
inline constexpr const char* ctrl1Min = "ctrl1Min";
inline constexpr const char* ctrl1Max = "ctrl1Max";
inline constexpr const char* ctrl2Min = "ctrl2Min";
inline constexpr const char* ctrl2Max = "ctrl2Max";
} // namespace ParamIDs

enum class ModType
{
    chorus = 0,
    flanger,
    symphonic,
    tremolo
};

enum class ReverbType
{
    reverbHall = 0,
    reverbRoom,
    reverbVocal,
    reverbPlate,
    earlyHall,
    earlyRandom,
    earlyReverse,
    earlyPlate,
    delay,
    echo,
    reverbPlusDelay,
    reverbIntoDelay,
    delayIntoReverb
};

enum class ControllerTarget
{
    none = 0,
    volume,
    compLevel,
    distDrive,
    eqMidGain,
    modMix,
    modSpeed,
    revMix,
    delayFeedback,
    reverbTime
};

struct StageStates
{
    bool compOn = true;
    bool distOn = false;
    bool eqOn = true;
    bool modOn = true;
    bool revOn = true;
    bool revBeforeMod = true;
};

struct CompressorPreset
{
    float thresholdDb = -24.0f;
    int ratioIndex = 0;
    float attackMs = 5.0f;
    float levelDb = 0.0f;
};

struct DistortionPreset
{
    float drive = 0.0f;
    float gateDb = -80.0f;
    float lpfHz = 16000.0f;
    bool lpfThru = true;
    float levelDb = 0.0f;
};

struct EQPreset
{
    float lowGainDb = 0.0f;
    float midGainDb = 0.0f;
    float midFreqHz = 1000.0f;
    float highGainDb = 0.0f;
    float levelDb = 0.0f;
};

struct ModPreset
{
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

struct ReverbDelayPreset
{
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

struct ControllerAssignment
{
    ControllerTarget target = ControllerTarget::none;
    float minValue = 0.0f;
    float maxValue = 1.0f;
};

struct Preset
{
    int programNumber = 0;
    juce::String name;
    StageStates stages;
    CompressorPreset comp;
    DistortionPreset dist;
    EQPreset eq;
    ModPreset mod;
    ReverbDelayPreset rev;
    ControllerAssignment ctrl1 { ControllerTarget::volume, 0.0f, 1.0f };
    ControllerAssignment ctrl2 { ControllerTarget::none, 0.0f, 1.0f };
    bool exactManualValues = false;
    juce::String transcriptionStatus;
};

const std::vector<Preset>& getFactoryPresets();
Preset makeInitialPreset();
Preset makeUserPreset(int programNumber);

juce::StringArray getProgramNames();
juce::StringArray getModTypeNames();
juce::StringArray getReverbTypeNames();
juce::StringArray getControllerTargetNames();

} // namespace se500
