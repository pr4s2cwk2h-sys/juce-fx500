#pragma once

#include "PresetData.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace se500
{
class PresetManager
{
public:
    PresetManager();

    const Preset& getPreset (int programNumber) const;
    const Preset& getCurrentPreset() const;
    int getCurrentProgram() const noexcept { return currentProgram; }

    void applyPresetToState (int programNumber, juce::AudioProcessorValueTreeState& state);
    void captureCurrentAsUserSlot (int programNumber, const juce::AudioProcessorValueTreeState& state);

    juce::String exportUserBankToJson() const;
    bool importUserBankFromJson (const juce::String& json);

    juce::ValueTree saveUserBankToTree() const;
    void restoreUserBankFromTree (const juce::ValueTree& tree);

private:
    static void setParam (juce::AudioProcessorValueTreeState& state, const char* id, float value);
    static float getParam (const juce::AudioProcessorValueTreeState& state, const char* id, float fallback);
    static juce::var presetToVar (const Preset& preset);
    static bool varToPreset (const juce::var& data, Preset& preset);

    std::array<Preset, 30> userPresets;
    Preset currentPreset;
    int currentProgram = 0;
};
} // namespace se500
