#pragma once

#include "../PluginProcessor.h"

#include <juce_gui_basics/juce_gui_basics.h>

namespace se500
{
class EditorViewComponent final : public juce::Component
{
public:
    explicit EditorViewComponent (SimulEffect500AudioProcessor& processor);
    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    void buildTabs();

    SimulEffect500AudioProcessor& audioProcessor;
    juce::TabbedComponent tabs { juce::TabbedButtonBar::TabsAtTop };
};
} // namespace se500
