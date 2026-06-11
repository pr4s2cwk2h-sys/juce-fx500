#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace se500
{
class LedButton final : public juce::TextButton
{
public:
    explicit LedButton (const juce::String& buttonText);
    void paintButton (juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};
} // namespace se500
