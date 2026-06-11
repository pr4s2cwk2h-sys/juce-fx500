#include "LedButton.h"

namespace se500
{
LedButton::LedButton (const juce::String& buttonText)
    : juce::TextButton (buttonText)
{
    setClickingTogglesState (true);
}

void LedButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    auto bounds = getLocalBounds().toFloat().reduced (1.0f);
    const auto on = getToggleState();
    const auto base = on ? juce::Colour (0xff263c35) : juce::Colour (0xff1d2024);
    const auto edge = highlighted ? juce::Colour (0xff8aa59a) : juce::Colour (0xff40464d);

    g.setColour (down ? base.brighter (0.12f) : base);
    g.fillRoundedRectangle (bounds, 5.0f);
    g.setColour (edge);
    g.drawRoundedRectangle (bounds, 5.0f, 1.0f);

    const auto led = bounds.removeFromLeft (18.0f).reduced (5.0f);
    g.setColour (on ? juce::Colour (0xffff5f48) : juce::Colour (0xff4a2421));
    g.fillEllipse (led);
    g.setColour (on ? juce::Colour (0xffffc4b8) : juce::Colour (0xff7a4038));
    g.drawEllipse (led, 1.0f);

    g.setColour (on ? juce::Colours::white : juce::Colour (0xffaeb5bd));
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawFittedText (getButtonText(), bounds.toNearestInt().reduced (2, 0), juce::Justification::centred, 1);
}
} // namespace se500
