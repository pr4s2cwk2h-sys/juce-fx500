#include "LCDComponent.h"

namespace se500
{
void LCDComponent::setLines (const juce::String& first, const juce::String& second)
{
    if (line1 == first && line2 == second)
        return;

    line1 = first;
    line2 = second;
    repaint();
}

void LCDComponent::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat().reduced (2.0f);
    g.setColour (juce::Colour (0xff0e1512));
    g.fillRoundedRectangle (bounds, 5.0f);
    g.setColour (juce::Colour (0xff5a725f));
    g.drawRoundedRectangle (bounds, 5.0f, 1.0f);

    g.setColour (juce::Colour (0xff9fd9a8));
    g.setFont (juce::FontOptions (18.0f, juce::Font::plain).withStyle ("Monospaced"));
    g.drawFittedText (line1.substring (0, 15), getLocalBounds().reduced (14, 8).removeFromTop (24),
                      juce::Justification::centredLeft, 1);
    g.drawFittedText (line2.substring (0, 15), getLocalBounds().reduced (14, 8).translated (0, 25).removeFromTop (24),
                      juce::Justification::centredLeft, 1);
}
} // namespace se500
