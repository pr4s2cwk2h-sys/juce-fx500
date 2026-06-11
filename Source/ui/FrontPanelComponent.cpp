#include "FrontPanelComponent.h"

namespace se500
{
FrontPanelComponent::FrontPanelComponent (SimulEffect500AudioProcessor& processor)
    : audioProcessor (processor)
{
    addAndMakeVisible (lcd);
    addAndMakeVisible (programBox);

    const auto names = getProgramNames();
    for (int i = 0; i < names.size(); ++i)
        programBox.addItem (names[i], i + 1);

    programAttachment = std::make_unique<ComboBoxAttachment> (audioProcessor.parameters, ParamIDs::program, programBox);

    for (auto* button : { &compButton, &distButton, &eqButton, &modButton, &revButton, &orderButton, &bypassButton })
        addAndMakeVisible (*button);

    for (auto* button : { &memoryDown, &memoryUp, &recallButton, &storeButton, &paramButton, &utilityButton })
        addAndMakeVisible (*button);

    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::compOn, compButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::distOn, distButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::eqOn, eqButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::modOn, modButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::revOn, revButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::revBeforeMod, orderButton));
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, ParamIDs::bypass, bypassButton));

    memoryDown.onClick = [this]
    {
        audioProcessor.loadProgram (juce::jmax (0, audioProcessor.getCurrentProgram() - 1));
    };
    memoryUp.onClick = [this]
    {
        audioProcessor.loadProgram (juce::jmin (90, audioProcessor.getCurrentProgram() + 1));
    };
    recallButton.onClick = [this]
    {
        audioProcessor.loadProgram (programBox.getSelectedId() - 1);
    };
    storeButton.onClick = [this]
    {
        const auto selected = programBox.getSelectedId() - 1;
        audioProcessor.storeCurrentToUserSlot (selected >= 61 ? selected : 61);
    };

    paramButton.setTooltip ("Switch to the editor tabs for detailed parameter editing.");
    utilityButton.setTooltip ("Global options are in the I/O tab.");

    startTimerHz (12);
}

FrontPanelComponent::~FrontPanelComponent()
{
    stopTimer();
}

void FrontPanelComponent::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff15181c));
    auto bounds = getLocalBounds().toFloat().reduced (8.0f);
    g.setColour (juce::Colour (0xff252a30));
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (juce::Colour (0xff4b525a));
    g.drawRoundedRectangle (bounds, 7.0f, 1.0f);

    g.setColour (juce::Colour (0xffd9dde1));
    g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    g.drawText ("SIMUL-EFFECT 500", 24, 18, 250, 24, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff6e7680));
    g.drawHorizontalLine (72, 18.0f, static_cast<float> (getWidth() - 18));
}

void FrontPanelComponent::resized()
{
    auto bounds = getLocalBounds().reduced (20);
    bounds.removeFromTop (38);

    auto top = bounds.removeFromTop (88);
    lcd.setBounds (top.removeFromLeft (260).reduced (0, 8));
    programBox.setBounds (top.removeFromLeft (220).reduced (12, 28));
    memoryDown.setBounds (top.removeFromLeft (42).reduced (4, 28));
    memoryUp.setBounds (top.removeFromLeft (42).reduced (4, 28));
    recallButton.setBounds (top.removeFromLeft (86).reduced (6, 28));
    storeButton.setBounds (top.removeFromLeft (80).reduced (6, 28));

    auto stages = bounds.removeFromTop (56);
    for (auto* button : { &compButton, &distButton, &eqButton, &modButton, &revButton, &orderButton, &bypassButton })
        button->setBounds (stages.removeFromLeft (96).reduced (5, 7));

    auto bottom = bounds.removeFromTop (52);
    paramButton.setBounds (bottom.removeFromLeft (100).reduced (5, 8));
    utilityButton.setBounds (bottom.removeFromLeft (110).reduced (5, 8));
}

void FrontPanelComponent::timerCallback()
{
    syncProgramDisplay();
}

void FrontPanelComponent::syncProgramDisplay()
{
    const auto program = audioProcessor.getCurrentProgram();
    const auto name = audioProcessor.getProgramName (program);
    const auto order = audioProcessor.parameters.getRawParameterValue (ParamIDs::revBeforeMod)->load() > 0.5f ? "REV->MOD" : "MOD->REV";
    lcd.setLines (juce::String (program).paddedLeft ('0', 2) + " " + name.fromFirstOccurrenceOf (" ", false, false), order);
}
} // namespace se500
