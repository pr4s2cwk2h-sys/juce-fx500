#pragma once

#include "PluginProcessor.h"
#include "ui/EditorViewComponent.h"
#include "ui/FrontPanelComponent.h"

#include <juce_gui_basics/juce_gui_basics.h>

class SimulEffect500AudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit SimulEffect500AudioProcessorEditor (SimulEffect500AudioProcessor& processorToUse);
    ~SimulEffect500AudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void setEditorMode (bool modern);

    SimulEffect500AudioProcessor& audioProcessor;
    juce::TextButton frontPanelButton { "Front Panel" };
    juce::TextButton editorButton { "Editor" };
    se500::FrontPanelComponent frontPanel;
    se500::EditorViewComponent editorView;
    bool showingModernEditor = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SimulEffect500AudioProcessorEditor)
};
