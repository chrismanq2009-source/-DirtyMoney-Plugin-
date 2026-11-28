
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DirtyMoneyKeyFinderAudioProcessorEditor
    : public juce::AudioProcessorEditor,
      private juce::Timer
{
public:
    explicit DirtyMoneyKeyFinderAudioProcessorEditor(
        DirtyMoneyKeyFinderAudioProcessor&);

    ~DirtyMoneyKeyFinderAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    DirtyMoneyKeyFinderAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label keyLabel;
    juce::Label modeLabel;
    juce::Label alternativesLabel;
    juce::Label alternativeOne;
    juce::Label alternativeTwo;
    juce::Label tuningLabel;

    juce::TextButton flatButton { "FLAT" };
    juce::TextButton sharpButton { "SHARP" };
    juce::TextButton transmitButton { "TRANSMIT KEY" };
    juce::TextButton scanButton { "DETECT KEY" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DirtyMoneyKeyFinderAudioProcessorEditor
    )
};
