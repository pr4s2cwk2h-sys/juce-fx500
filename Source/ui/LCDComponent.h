#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace se500
{
class LCDComponent final : public juce::Component
{
public:
    void setLines (const juce::String& first, const juce::String& second);
    void paint (juce::Graphics& g) override;

private:
    juce::String line1 = "40 Soft Focus";
    juce::String line2 = "REV->MOD";
};
} // namespace se500
