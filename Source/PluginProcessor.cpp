#include <numeric>
#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <cmath>
#include <algorithm>

DirtyMoneyKeyFinderAudioProcessor::
DirtyMoneyKeyFinderAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

void DirtyMoneyKeyFinderAudioProcessor::prepareToPlay(
    double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    currentSampleRate = sampleRate;
    writePosition = 0;
    fftData.fill(0.0f);
    detectedKey = "WAITING";
    detectedScale = "MAJOR";
    detectedConfidence = 0.0f;
}

void DirtyMoneyKeyFinderAudioProcessor::releaseResources()
{
}

void DirtyMoneyKeyFinderAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    const int channels = getTotalNumInputChannels();

    for (int channel = channels;
         channel < getTotalNumOutputChannels(); ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }

    const int inputChannels = buffer.getNumChannels();

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        float monoSample = 0.0f;

        for (int channel = 0; channel < inputChannels; ++channel)
            monoSample += buffer.getReadPointer(channel)[sample];

        monoSample /= juce::jmax(1, inputChannels);

        fftData[writePosition++] = monoSample;

        if (writePosition >= fftSize)
        {
            analyzeAudio();
            writePosition = 0;
        }
    }
}

void DirtyMoneyKeyFinderAudioProcessor::analyzeAudio()
{
    auto data = fftData;

    float peak = 0.0f;

    for (int i = 0; i < fftSize; ++i)
        peak = juce::jmax(peak, std::abs(data[i]));

    if (peak < 0.0001f)
        return;

    window.multiplyWithWindowingTable(data.data(), fftSize);

    fft.performFrequencyOnlyForwardTransform(data.data());

    chroma.fill(0.0f);

    for (int bin = 2; bin < fftSize / 2; ++bin)
    {
        const float frequency =
            bin * static_cast<float>(currentSampleRate) / fftSize;

        if (frequency < 40.0f || frequency > 5000.0f)
            continue;

        const float magnitude = data[bin];

        if (magnitude < 0.001f)
            continue;

        const float midiNote =
            69.0f + 12.0f * std::log2(frequency / 440.0f);

        const int note =
            (static_cast<int>(std::round(midiNote)) % 12 + 12) % 12;

        chroma[note] += magnitude;
    }

    const float total =
        std::accumulate(chroma.begin(), chroma.end(), 0.0f);

    if (total < 0.001f)
        return;

    for (auto& value : chroma)
        value /= total;

    static constexpr float majorProfile[12] = {
        6.35f, 2.23f, 3.48f, 2.33f,
        4.38f, 4.09f, 2.52f, 5.19f,
        2.39f, 3.66f, 2.29f, 2.88f
    };

    static constexpr float minorProfile[12] = {
        6.33f, 2.68f, 3.52f, 5.38f,
        2.60f, 3.53f, 2.54f, 4.75f,
        3.98f, 2.69f, 3.34f, 3.17f
    };

    static const char* noteNames[12] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };

 
auto correlation = [&](const float* profile, int root)
{
    float meanChroma = 0.0f;
    float meanProfile = 0.0f;

    for (int i = 0; i < 12; ++i)
    {
        meanChroma += chroma[i];
        meanProfile += profile[i];
    }

    meanChroma /= 12.0f;
    meanProfile /= 12.0f;

    float numerator = 0.0f;
    float denominatorA = 0.0f;
    float denominatorB = 0.0f;

    for (int i = 0; i < 12; ++i)
    {
        const float a = chroma[i] - meanChroma;
        const float b =
            profile[(i - root + 12) % 12] - meanProfile;

        numerator += a * b;
        denominatorA += a * a;
        denominatorB += b * b;
    }

    return numerator /
        (std::sqrt(denominatorA * denominatorB) + 0.000001f);
};
   
float bestScore = -1000.0f;
float secondScore = -1000.0f;
float thirdScore = -1000.0f;

int bestRoot = 0;
int secondRoot = 0;
int thirdRoot = 0;

int bestMode = 0;
int secondMode = 0;
int thirdMode = 0;

for (int root = 0; root < 12; ++root)
{
    for (int mode = 0; mode < 2; ++mode)
    {
        const float score = correlation(
            mode == 0 ? majorProfile : minorProfile,
            root);

        if (score > bestScore)
        {
            thirdScore = secondScore;
            thirdRoot = secondRoot;
            thirdMode = secondMode;

            secondScore = bestScore;
            secondRoot = bestRoot;
            secondMode = bestMode;

            bestScore = score;
            bestRoot = root;
            bestMode = mode;
        }
        else if (score > secondScore)
        {
            thirdScore = secondScore;
            thirdRoot = secondRoot;
            thirdMode = secondMode;

            secondScore = score;
            secondRoot = root;
            secondMode = mode;
        }
        else if (score > thirdScore)
        {
            thirdScore = score;
            thirdRoot = root;
            thirdMode = mode;
        }
    }
}

detectedKey = noteNames[bestRoot];
detectedScale = bestMode == 1 ? "MINOR" : "MAJOR";

alternativeKeyOne =
    juce::String(noteNames[secondRoot]) +
    (secondMode == 1 ? " MINOR" : " MAJOR");

alternativeKeyTwo =
    juce::String(noteNames[thirdRoot]) +
    (thirdMode == 1 ? " MINOR" : " MAJOR");

detectedConfidence = juce::jlimit(
    0.0f, 100.0f,
    (bestScore + 1.0f) * 50.0f);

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

const juce::String
DirtyMoneyKeyFinderAudioProcessor::getName() const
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
