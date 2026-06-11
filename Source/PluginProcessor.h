#pragma once

#include "dsp/CompressorStage.h"
#include "dsp/DistortionStage.h"
#include "dsp/EQStage.h"
#include "dsp/ModulationStage.h"
#include "dsp/ReverbDelayStage.h"
#include "dsp/VintageIO.h"
#include "presets/PresetManager.h"

#include <juce_audio_processors/juce_audio_processors.h>

class SimulEffect500AudioProcessor final : public juce::AudioProcessor
{
public:
    SimulEffect500AudioProcessor();
    ~SimulEffect500AudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlock (juce::AudioBuffer<double>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 40.0; }

    int getNumPrograms() override { return 91; }
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    juce::AudioProcessorParameter* getBypassParameter() const override;

    juce::AudioProcessorValueTreeState parameters;
    se500::PresetManager& getPresetManager() noexcept { return presetManager; }
    const se500::PresetManager& getPresetManager() const noexcept { return presetManager; }

    void loadProgram (int programNumber);
    void storeCurrentToUserSlot (int programNumber);

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    float getFloat (const char* id, float fallback = 0.0f) const;
    bool getBool (const char* id, bool fallback = false) const;
    int getInt (const char* id, int fallback = 0) const;

    se500::VintageIOParams readVintageParams() const;
    se500::CompressorParams readCompressorParams() const;
    se500::DistortionParams readDistortionParams() const;
    se500::EQParams readEQParams() const;
    se500::ModulationParams readModulationParams() const;
    se500::ReverbDelayParams readReverbDelayParams() const;

    void handleMidi (juce::MidiBuffer& midi);
    void applyController (int controllerNumber, float value01);
    void applyControllerToTarget (int targetIndex, float minNorm, float maxNorm, float value01);
    void enforceStereoBuffer (juce::AudioBuffer<float>& buffer);
    void applyMonoFrontEnd (juce::AudioBuffer<float>& buffer);

    se500::PresetManager presetManager;
    se500::VintageIO vintageIO;
    se500::CompressorStage compressor;
    se500::DistortionStage distortion;
    se500::EQStage eq;
    se500::ModulationStage modulation;
    se500::ReverbDelayStage reverbDelay;
    juce::AudioBuffer<float> dryBuffer;
    int lastProgramValue = 40;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SimulEffect500AudioProcessor)
};
