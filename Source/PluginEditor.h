
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DirtyMoneyKeyFinderAudioProcessorEditor
    : public juce::AudioProcessorEditor
{
public:
    explicit DirtyMoneyKeyFinderAudioProcessorEditor(
        DirtyMoneyKeyFinderAudioProcessor&);

    ~DirtyMoneyKeyFinderAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DirtyMoneyKeyFinderAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label keyLabel;
    juce::Label scaleLabel;
    juce::Label confidenceLabel;
    juce::TextButton scanButton { "SCAN AUDIO" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DirtyMoneyKeyFinderAudioProcessorEditor
    )
};
