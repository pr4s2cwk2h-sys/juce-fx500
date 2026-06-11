#include "PluginEditor.h"

SimulEffect500AudioProcessorEditor::SimulEffect500AudioProcessorEditor (SimulEffect500AudioProcessor& processorToUse)
    : AudioProcessorEditor (&processorToUse),
      audioProcessor (processorToUse),
      frontPanel (processorToUse),
      editorView (processorToUse)
{
    addAndMakeVisible (frontPanelButton);
    addAndMakeVisible (editorButton);
    addAndMakeVisible (frontPanel);
    addChildComponent (editorView);

    frontPanelButton.onClick = [this] { setEditorMode (false); };
    editorButton.onClick = [this] { setEditorMode (true); };

    frontPanelButton.setClickingTogglesState (true);
    editorButton.setClickingTogglesState (true);
    frontPanelButton.setRadioGroupId (1001);
    editorButton.setRadioGroupId (1001);
    frontPanelButton.setToggleState (true, juce::dontSendNotification);

    setResizable (true, true);
    setResizeLimits (760, 420, 1280, 820);
    setSize (920, 560);
}

void SimulEffect500AudioProcessorEditor::setEditorMode (bool modern)
{
    showingModernEditor = modern;
    frontPanel.setVisible (! modern);
    editorView.setVisible (modern);
    frontPanelButton.setToggleState (! modern, juce::dontSendNotification);
    editorButton.setToggleState (modern, juce::dontSendNotification);
}

void SimulEffect500AudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff101317));
}

void SimulEffect500AudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    auto header = bounds.removeFromTop (42).reduced (10, 7);
    frontPanelButton.setBounds (header.removeFromLeft (116));
    editorButton.setBounds (header.removeFromLeft (92).reduced (8, 0));
    frontPanel.setBounds (bounds);
    editorView.setBounds (bounds);
}
