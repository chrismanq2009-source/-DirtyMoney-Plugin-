
#include "PluginEditor.h"

DirtyMoneyKeyFinderAudioProcessorEditor::
DirtyMoneyKeyFinderAudioProcessorEditor(
    DirtyMoneyKeyFinderAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(720, 480);

    auto styleLabel = [](juce::Label& label,
                         juce::String text,
                         float size,
                         juce::Colour colour)
    {
        label.setText(text, juce::dontSendNotification);
        label.setFont(juce::Font(size, juce::Font::bold));
        label.setColour(juce::Label::textColourId, colour);
        label.setJustificationType(juce::Justification::centred);
    };

    styleLabel(titleLabel, "DIRTYMONEY | KEYFINDER",
               20.0f, juce::Colours::white);

    styleLabel(keyLabel, "WAITING",
               76.0f, juce::Colour(0xffeaf6ff));

    styleLabel(modeLabel, "LISTENING FOR AUDIO",
               20.0f, juce::Colour(0xffc4d9ff));

    styleLabel(alternativesLabel, "ALTERNATIVE SCALES",
               14.0f, juce::Colour(0xff9eb9db));

    styleLabel(alternativeOne, "--",
               23.0f, juce::Colours::white);

    styleLabel(alternativeTwo, "--",
               23.0f, juce::Colours::white);

    styleLabel(tuningLabel, "REFERENCE TUNING   A = 440 Hz",
               12.0f, juce::Colour(0xffaab5c5));

    auto styleButton = [](juce::TextButton& button)
    {
        button.setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff263d68));

        button.setColour(
            juce::TextButton::textColourOffId,
            juce::Colours::white);

        button.setColour(
            juce::TextButton::buttonOnColourId,
            juce::Colour(0xff386cc0));
    };

    styleButton(flatButton);
    styleButton(sharpButton);
    styleButton(transmitButton);
    styleButton(scanButton);

    addAndMakeVisible(titleLabel);
    addAndMakeVisible(keyLabel);
    addAndMakeVisible(modeLabel);
    addAndMakeVisible(alternativesLabel);
    addAndMakeVisible(alternativeOne);
    addAndMakeVisible(alternativeTwo);
    addAndMakeVisible(tuningLabel);

    addAndMakeVisible(flatButton);
    addAndMakeVisible(sharpButton);
    addAndMakeVisible(transmitButton);
    addAndMakeVisible(scanButton);

    startTimerHz(5);
}


void DirtyMoneyKeyFinderAudioProcessorEditor::timerCallback()
{
    keyLabel.setText(
        audioProcessor.detectedKey,
        juce::dontSendNotification);

    modeLabel.setText(
        audioProcessor.detectedScale,
        juce::dontSendNotification);

    alternativeOne.setText(
        audioProcessor.alternativeKeyOne,
        juce::dontSendNotification);

    alternativeTwo.setText(
        audioProcessor.alternativeKeyTwo,
        juce::dontSendNotification);

    if (audioProcessor.detectedKey == "WAITING")
    {
        modeLabel.setText(
            "LISTENING FOR AUDIO",
            juce::dontSendNotification);
    }

    repaint();
}

}

void DirtyMoneyKeyFinderAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.fillAll(juce::Colour(0xff10131b));

    g.setColour(juce::Colour(0xff252d40));
    g.fillRoundedRectangle(bounds.reduced(8.0f), 12.0f);

    g.setColour(juce::Colour(0xff536b98));
    g.drawRoundedRectangle(bounds.reduced(8.0f), 12.0f, 1.5f);

    g.setColour(juce::Colour(0xff435779));
    g.drawLine(22.0f, 58.0f,
               getWidth() - 22.0f, 58.0f, 1.0f);

    auto oval = juce::Rectangle<float>(
        205.0f, 78.0f, 310.0f, 185.0f);

    juce::ColourGradient gradient(
        juce::Colour(0xff294c8d),
        oval.getTopLeft(),
        juce::Colour(0xff111d3b),
        oval.getBottomRight(),
        false);

    gradient.addColour(0.5, juce::Colour(0xff356ab2));

    g.setGradientFill(gradient);
    g.fillEllipse(oval);

    g.setColour(juce::Colour(0xff769bd8));
    g.drawEllipse(oval, 2.0f);

    g.setColour(juce::Colours::white.withAlpha(0.10f));
    g.drawEllipse(oval.reduced(7.0f), 1.0f);

    g.setColour(juce::Colour(0xff1a2233));
    g.fillRoundedRectangle(
        35.0f, 295.0f,
        getWidth() - 70.0f, 90.0f, 8.0f);

    g.setColour(juce::Colour(0xff435779));
    g.drawRoundedRectangle(
        35.0f, 295.0f,
        getWidth() - 70.0f, 90.0f, 8.0f, 1.0f);
}

void DirtyMoneyKeyFinderAudioProcessorEditor::resized()
{
    auto width = getWidth();

    titleLabel.setBounds(25, 15, width - 50, 35);

    keyLabel.setBounds(260, 105, 200, 100);
    modeLabel.setBounds(260, 205, 200, 35);

    alternativesLabel.setBounds(35, 300, width - 70, 25);

    alternativeOne.setBounds(110, 335, 180, 35);
    alternativeTwo.setBounds(430, 335, 180, 35);

    flatButton.setBounds(35, 405, 85, 32);
    sharpButton.setBounds(130, 405, 85, 32);

    transmitButton.setBounds(width - 225, 405, 105, 32);
    scanButton.setBounds(width - 110, 405, 85, 32);

    tuningLabel.setBounds(240, 405, 230, 32);
}
