
#include "PluginProcessor.h"
#include "PluginEditor.h"

DirtyMoneyKeyFinderAudioProcessor::DirtyMoneyKeyFinderAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

void DirtyMoneyKeyFinderAudioProcessor::prepareToPlay(
    double sampleRate, int samplesPerBlock)
{
    analysisBuffer.setSize(1, samplesPerBlock);
    detectedKey = "Listening...";
}

void DirtyMoneyKeyFinderAudioProcessor::releaseResources()
{
}

void DirtyMoneyKeyFinderAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    auto totalInputChannels = getTotalNumInputChannels();
    auto totalOutputChannels = getTotalNumOutputChannels();

    for (int channel = totalInputChannels;
         channel < totalOutputChannels; ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }
}

juce::AudioProcessorEditor*
DirtyMoneyKeyFinderAudioProcessor::createEditor()
{
    return new DirtyMoneyKeyFinderAudioProcessorEditor(*this);
}

bool DirtyMoneyKeyFinderAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String DirtyMoneyKeyFinderAudioProcessor::getName() const
{
    return "DirtyMoney KeyFinder";
}

bool DirtyMoneyKeyFinderAudioProcessor::acceptsMidi() const
{
    return false;
}

bool DirtyMoneyKeyFinderAudioProcessor::producesMidi() const
{
    return false;
}

bool DirtyMoneyKeyFinderAudioProcessor::isMidiEffect() const
{
    return false;
}

double DirtyMoneyKeyFinderAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DirtyMoneyKeyFinderAudioProcessor::getNumPrograms()
{
    return 1;
}

int DirtyMoneyKeyFinderAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DirtyMoneyKeyFinderAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String
DirtyMoneyKeyFinderAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void DirtyMoneyKeyFinderAudioProcessor::changeProgramName(
    int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void DirtyMoneyKeyFinderAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    juce::ignoreUnused(destData);
}

void DirtyMoneyKeyFinderAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DirtyMoneyKeyFinderAudioProcessor();
}
