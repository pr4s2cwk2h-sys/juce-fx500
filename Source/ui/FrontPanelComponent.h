#pragma once

#include "LCDComponent.h"
#include "LedButton.h"
#include "../PluginProcessor.h"

#include <juce_gui_basics/juce_gui_basics.h>

namespace se500
{
class FrontPanelComponent final : public juce::Component, private juce::Timer
{
public:
    explicit FrontPanelComponent (SimulEffect500AudioProcessor& processor);
    ~FrontPanelComponent() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void syncProgramDisplay();

    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    SimulEffect500AudioProcessor& audioProcessor;
    LCDComponent lcd;
    juce::ComboBox programBox;
    LedButton compButton { "COMP" };
    LedButton distButton { "DIST" };
    LedButton eqButton { "EQ" };
    LedButton modButton { "MOD" };
    LedButton revButton { "REV" };
    LedButton orderButton { "REV/MOD" };
    LedButton bypassButton { "BYPASS" };
    juce::TextButton memoryDown { "-" };
    juce::TextButton memoryUp { "+" };
    juce::TextButton recallButton { "RECALL" };
    juce::TextButton storeButton { "STORE" };
    juce::TextButton paramButton { "PARAM" };
    juce::TextButton utilityButton { "UTILITY" };

    std::vector<std::unique_ptr<ButtonAttachment>> buttonAttachments;
    std::unique_ptr<ComboBoxAttachment> programAttachment;
};
} // namespace se500
