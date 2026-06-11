#include "EditorViewComponent.h"

namespace se500
{
namespace
{
class ParamPage final : public juce::Component
{
public:
    explicit ParamPage (juce::AudioProcessorValueTreeState& state)
        : apvts (state)
    {
    }

    void addSlider (const char* id, const juce::String& text, const juce::String& suffix = {})
    {
        auto slider = std::make_unique<juce::Slider> (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow);
        auto label = std::make_unique<juce::Label>();
        slider->setTextValueSuffix (suffix);
        slider->setDoubleClickReturnValue (true, apvts.getParameter (id)->getDefaultValue());
        label->setText (text, juce::dontSendNotification);
        label->setJustificationType (juce::Justification::centred);
        addAndMakeVisible (*slider);
        addAndMakeVisible (*label);
        sliderAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, id, *slider));
        sliders.push_back (std::move (slider));
        labels.push_back (std::move (label));
    }

    void addToggle (const char* id, const juce::String& text)
    {
        auto button = std::make_unique<juce::ToggleButton> (text);
        addAndMakeVisible (*button);
        buttonAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (apvts, id, *button));
        buttons.push_back (std::move (button));
    }

    void addChoice (const char* id, const juce::String& text, const juce::StringArray& items)
    {
        auto box = std::make_unique<juce::ComboBox>();
        auto label = std::make_unique<juce::Label>();
        for (int i = 0; i < items.size(); ++i)
            box->addItem (items[i], i + 1);

        label->setText (text, juce::dontSendNotification);
        label->setJustificationType (juce::Justification::centred);
        addAndMakeVisible (*box);
        addAndMakeVisible (*label);
        comboAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (apvts, id, *box));
        combos.push_back (std::move (box));
        comboLabels.push_back (std::move (label));
    }

    void resized() override
    {
        auto bounds = getLocalBounds().reduced (14);
        auto choiceRow = bounds.removeFromTop (64);
        for (size_t i = 0; i < combos.size(); ++i)
        {
            auto cell = choiceRow.removeFromLeft (190).reduced (6);
            comboLabels[i]->setBounds (cell.removeFromTop (20));
            combos[i]->setBounds (cell.removeFromTop (28));
        }

        auto toggleRow = bounds.removeFromTop (34);
        for (auto& button : buttons)
            button->setBounds (toggleRow.removeFromLeft (160).reduced (4, 2));

        const auto sliderW = 112;
        const auto sliderH = 132;
        int x = bounds.getX();
        int y = bounds.getY();
        const auto right = bounds.getRight();

        for (size_t i = 0; i < sliders.size(); ++i)
        {
            if (x + sliderW > right)
            {
                x = bounds.getX();
                y += sliderH;
            }

            labels[i]->setBounds (x, y, sliderW, 20);
            sliders[i]->setBounds (x, y + 20, sliderW, sliderH - 24);
            x += sliderW;
        }
    }

private:
    juce::AudioProcessorValueTreeState& apvts;
    std::vector<std::unique_ptr<juce::Slider>> sliders;
    std::vector<std::unique_ptr<juce::Label>> labels;
    std::vector<std::unique_ptr<juce::ToggleButton>> buttons;
    std::vector<std::unique_ptr<juce::ComboBox>> combos;
    std::vector<std::unique_ptr<juce::Label>> comboLabels;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAttachments;
};
} // namespace

EditorViewComponent::EditorViewComponent (SimulEffect500AudioProcessor& processor)
    : audioProcessor (processor)
{
    addAndMakeVisible (tabs);
    buildTabs();
}

void EditorViewComponent::buildTabs()
{
    auto makePage = [this] (const juce::String& name)
    {
        auto* page = new ParamPage (audioProcessor.parameters);
        tabs.addTab (name, juce::Colour (0xff20252b), page, true);
        return page;
    };

    auto* comp = makePage ("COMP");
    comp->addToggle (ParamIDs::compOn, "COMP");
    comp->addChoice (ParamIDs::compRatio, "RAT", { "1/2", "1/4", "1/8", "1/inf" });
    comp->addSlider (ParamIDs::compThreshold, "THR", " dB");
    comp->addSlider (ParamIDs::compAttack, "ATK", " ms");
    comp->addSlider (ParamIDs::compLevel, "LVL", " dB");

    auto* dist = makePage ("DIST");
    dist->addToggle (ParamIDs::distOn, "DIST");
    dist->addToggle (ParamIDs::distLpfThru, "LPF THRU");
    dist->addSlider (ParamIDs::distDrive, "DST", "%");
    dist->addSlider (ParamIDs::distGate, "TRG", " dB");
    dist->addSlider (ParamIDs::distLpf, "LPF", " Hz");
    dist->addSlider (ParamIDs::distLevel, "LVL", " dB");

    auto* eq = makePage ("EQ");
    eq->addToggle (ParamIDs::eqOn, "EQ");
    eq->addSlider (ParamIDs::eqLowGain, "LoG", " dB");
    eq->addSlider (ParamIDs::eqMidGain, "MiG", " dB");
    eq->addSlider (ParamIDs::eqMidFreq, "MiF", " Hz");
    eq->addSlider (ParamIDs::eqHighGain, "HiG", " dB");
    eq->addSlider (ParamIDs::eqLevel, "LVL", " dB");

    auto* mod = makePage ("MOD");
    mod->addToggle (ParamIDs::modOn, "MOD");
    mod->addChoice (ParamIDs::modType, "Type", getModTypeNames());
    mod->addSlider (ParamIDs::modSpeed, "SPEED", " Hz");
    mod->addSlider (ParamIDs::modPmd, "PMD", "%");
    mod->addSlider (ParamIDs::modAmd, "AMD", "%");
    mod->addSlider (ParamIDs::modDepth, "DEP", "%");
    mod->addSlider (ParamIDs::modDelay, "DLY", " ms");
    mod->addSlider (ParamIDs::modFeedback, "FB", "%");
    mod->addSlider (ParamIDs::modMix, "MIX", "%");
    mod->addSlider (ParamIDs::modPhase, "PH", "");
    mod->addSlider (ParamIDs::modLevel, "LVL", " dB");

    auto* rev = makePage ("REV");
    rev->addToggle (ParamIDs::revOn, "REV");
    rev->addToggle (ParamIDs::revBeforeMod, "REV before MOD");
    rev->addChoice (ParamIDs::revType, "Type", getReverbTypeNames());
    rev->addSlider (ParamIDs::delayLeft, "L-DLY", " ms");
    rev->addSlider (ParamIDs::delayRight, "R-DLY", " ms");
    rev->addSlider (ParamIDs::delayFeedback, "FB", "%");
    rev->addSlider (ParamIDs::delayBalance, "L/R", "%");
    rev->addSlider (ParamIDs::delayMix, "DMX", "%");
    rev->addSlider (ParamIDs::revTime, "RVT", " s");
    rev->addSlider (ParamIDs::reverbMix, "RMX", "%");
    rev->addSlider (ParamIDs::revMix, "MIX", "%");
    rev->addSlider (ParamIDs::revLevel, "LVL", " dB");

    auto* io = makePage ("I/O");
    io->addToggle (ParamIDs::monoFrontEnd, "Mono front end");
    io->addToggle (ParamIDs::authentic441, "Authentic 44.1k color");
    io->addToggle (ParamIDs::sixteenBit, "16-bit conversion");
    io->addToggle (ParamIDs::vintageNoise, "Vintage noise");
    io->addToggle (ParamIDs::vintageBypass, "Vintage bypass color");
    io->addSlider (ParamIDs::inputGain, "Input", " dB");
    io->addSlider (ParamIDs::dryWet, "Dry/Wet", "%");
    io->addSlider (ParamIDs::outputGain, "Output", " dB");

    auto* presets = makePage ("PRESETS");
    presets->addChoice (ParamIDs::program, "Program", getProgramNames());
    presets->addChoice (ParamIDs::ctrl1Target, "CTRL1 Target", getControllerTargetNames());
    presets->addChoice (ParamIDs::ctrl2Target, "CTRL2 Target", getControllerTargetNames());
    presets->addSlider (ParamIDs::ctrl1Source, "CTRL1 CC", "");
    presets->addSlider (ParamIDs::ctrl2Source, "CTRL2 CC", "");
    presets->addSlider (ParamIDs::ctrl1Min, "CTRL1 Min", "");
    presets->addSlider (ParamIDs::ctrl1Max, "CTRL1 Max", "");
    presets->addSlider (ParamIDs::ctrl2Min, "CTRL2 Min", "");
    presets->addSlider (ParamIDs::ctrl2Max, "CTRL2 Max", "");
}

void EditorViewComponent::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff171b20));
}

void EditorViewComponent::resized()
{
    tabs.setBounds (getLocalBounds());
}
} // namespace se500
