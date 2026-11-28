
#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>

class DirtyMoneyKeyFinderAudioProcessor
    : public juce::AudioProcessor
{
public:
    DirtyMoneyKeyFinderAudioProcessor();
    ~DirtyMoneyKeyFinderAudioProcessor() override = default;

    void prepareToPlay(double sampleRate,
                       int samplesPerBlock) override;

    void releaseResources() override;

    void processBlock(juce::AudioBuffer<float>&,
                      juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index,
                           const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data,
                             int sizeInBytes) override;

    juce::String detectedKey = "WAITING";
juce::String detectedScale = "MAJOR";

juce::String alternativeKeyOne = "--";
juce::String alternativeKeyTwo = "--";

float detectedConfidence = 0.0f;

    void analyzeAudio();

private:
    static constexpr int fftOrder = 12;
    static constexpr int fftSize = 1 << fftOrder;

    juce::dsp::FFT fft { fftOrder };

    juce::dsp::WindowingFunction<float> window {
        fftSize,
        juce::dsp::WindowingFunction<float>::hann
    };

    std::array<float, fftSize * 2> fftData {};

    int writePosition = 0;

    double currentSampleRate = 44100.0;

    std::atomic<bool> analysisReady { false };

    std::array<float, 12> chroma {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DirtyMoneyKeyFinderAudioProcessor
    )
};
