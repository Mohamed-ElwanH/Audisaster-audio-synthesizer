#include "MainComponent.h"
#include "PlayerGUI.h"
#include "PlayerAudio.h"

MainComponent::MainComponent()
{

    //players
    addAndMakeVisible(player1);
    addAndMakeVisible(player2);

    //unique session files for each player
    player1.getAudioPlayer().setSessionFileName("Player1_Session.json");
    player2.getAudioPlayer().setSessionFileName("Player2_Session.json");

player1.onToggleView = [this]()
{
    isSingleView = !isSingleView;

    player2.setVisible(!isSingleView);
    player1VolumeSlider.setVisible(!isSingleView);
    player2VolumeSlider.setVisible(!isSingleView);
    masterVolumeSlider.setVisible(!isSingleView);
    player1VolumeLabel.setVisible(!isSingleView);
    player2VolumeLabel.setVisible(!isSingleView);
    masterVolumeLabel.setVisible(!isSingleView);

      player1.setSingleView(isSingleView);
    if (!isSingleView) {
        player2.setSingleView(false);
    }
    resized();
};


    //Player1 Volume Slider
    player1VolumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    player1VolumeSlider.setRange(0.0, 1.0, 0.01);
    player1VolumeSlider.setValue(1.0);
    player1VolumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    player1VolumeSlider.onValueChange = [this]() {
        player1Gain = (float)player1VolumeSlider.getValue();
        };
    addAndMakeVisible(player1VolumeSlider);

    //Player2 Volume Slider
    player2VolumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    player2VolumeSlider.setRange(0.0, 1.0, 0.01);
    player2VolumeSlider.setValue(1.0);
    player2VolumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    player2VolumeSlider.onValueChange = [this]() {
        player2Gain = (float)player2VolumeSlider.getValue();
        };
    addAndMakeVisible(player2VolumeSlider);

    //Master Volume Slider
    masterVolumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    masterVolumeSlider.setRange(0.0, 1.0, 0.01);
    masterVolumeSlider.setValue(1.0);
    masterVolumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    masterVolumeSlider.onValueChange = [this]() {
        masterGain = (float)masterVolumeSlider.getValue();
        };
    addAndMakeVisible(masterVolumeSlider);

    //Labels
    player1VolumeLabel.setText("Track A", juce::dontSendNotification);
    player1VolumeLabel.setJustificationType(juce::Justification::centred);
    player1VolumeLabel.setFont(juce::Font(14.0f, juce::Font::bold));
    addAndMakeVisible(player1VolumeLabel);

    player2VolumeLabel.setText("Track B", juce::dontSendNotification);
    player2VolumeLabel.setJustificationType(juce::Justification::centred);
    player2VolumeLabel.setFont(juce::Font(14.0f, juce::Font::bold));
    addAndMakeVisible(player2VolumeLabel);

    masterVolumeLabel.setText("Master", juce::dontSendNotification);
    masterVolumeLabel.setJustificationType(juce::Justification::centred);
    masterVolumeLabel.setFont(juce::Font(14.0f, juce::Font::bold));
    addAndMakeVisible(masterVolumeLabel);

    ////labels for players
    //player1TitleLabel.setText("PLAYER 1", juce::dontSendNotification);
    //player1TitleLabel.setJustificationType(juce::Justification::centred);
    //player1TitleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    //player1TitleLabel.setColour(juce::Label::backgroundColourId, juce::Colours::darkblue);
    //player1TitleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    //addAndMakeVisible(player1TitleLabel);

    //player2TitleLabel.setText("PLAYER 2", juce::dontSendNotification);
    //player2TitleLabel.setJustificationType(juce::Justification::centred);
    //player2TitleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    //player2TitleLabel.setColour(juce::Label::backgroundColourId, juce::Colours::darkred);
    //player2TitleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    //addAndMakeVisible(player2TitleLabel);

    //mixerTitleLabel.setText("MIXER", juce::dontSendNotification);
    //mixerTitleLabel.setJustificationType(juce::Justification::centred);
    //mixerTitleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    //mixerTitleLabel.setColour(juce::Label::backgroundColourId, juce::Colours::darkgreen);
    //mixerTitleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    //addAndMakeVisible(mixerTitleLabel);

    setSize(1500, 700);
    setAudioChannels(0, 2);

    player1.getAudioPlayer().LoadSession();
    player2.getAudioPlayer().LoadSession();
}

MainComponent::~MainComponent()
{
    player1.getAudioPlayer().SaveSession();  
    player2.getAudioPlayer().SaveSession();  
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    bufferToFill.clearActiveBufferRegion();

    juce::AudioBuffer<float> tempBuffer1(bufferToFill.buffer->getNumChannels(),
        bufferToFill.numSamples);
    juce::AudioBuffer<float> tempBuffer2(bufferToFill.buffer->getNumChannels(),
        bufferToFill.numSamples);

    juce::AudioSourceChannelInfo tempInfo1(&tempBuffer1, 0, bufferToFill.numSamples);
    player1.getNextAudioBlock(tempInfo1);

    juce::AudioSourceChannelInfo tempInfo2(&tempBuffer2, 0, bufferToFill.numSamples);
    player2.getNextAudioBlock(tempInfo2);

    for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
    {
        float* outputData = bufferToFill.buffer->getWritePointer(channel, bufferToFill.startSample);
        const float* input1Data = tempBuffer1.getReadPointer(channel);
        const float* input2Data = tempBuffer2.getReadPointer(channel);

        for (int sample = 0; sample < bufferToFill.numSamples; ++sample)
        {
            outputData[sample] = (input1Data[sample] * player1Gain +
                input2Data[sample] * player2Gain) * masterGain;
        }
    }
}

void MainComponent::resized()
{
    const int mixerWidth = 250;
    const int playerWidth = (getWidth() - mixerWidth) / 2;
    const int titleHeight = 30;
    if (isSingleView)
    {
        player1.setBounds(0, 0, getWidth(), getHeight());
    }
    else
    {
        const int playerWidth = (getWidth() - mixerWidth) / 2;
        player1.setBounds(0, 0, playerWidth, getHeight());
        player2.setBounds(playerWidth, 0, playerWidth, getHeight());
    }
    //Player1 title and area
    player1TitleLabel.setBounds(0, 0, playerWidth, titleHeight);
   // player1.setBounds(0, titleHeight, playerWidth, getHeight() - titleHeight);

    //Player2 title and area
    player2TitleLabel.setBounds(playerWidth, 0, playerWidth, titleHeight);
   // player2.setBounds(playerWidth, titleHeight, playerWidth, getHeight() - titleHeight);
  

    //Mixer section
    int mixerX = playerWidth * 2;
    mixerTitleLabel.setBounds(mixerX, 0, mixerWidth, titleHeight);

    int mixerContentY = titleHeight + 20;
    int sliderWidth = 60;
    int sliderHeight = getHeight() - titleHeight - 100;
    int labelHeight = 25;

    //Calculate spacing for 3 sliders
    int totalSlidersWidth = sliderWidth * 3;
    int spacing = (mixerWidth - totalSlidersWidth) / 4;

    //Player1 Volume
    int x = mixerX + spacing;
    player1VolumeLabel.setBounds(x, mixerContentY, sliderWidth, labelHeight);
    player1VolumeSlider.setBounds(x, mixerContentY + labelHeight + 5, sliderWidth, sliderHeight);

    //Player2 Volume
    x += sliderWidth + spacing;
    player2VolumeLabel.setBounds(x, mixerContentY, sliderWidth, labelHeight);
    player2VolumeSlider.setBounds(x, mixerContentY + labelHeight + 5, sliderWidth, sliderHeight);

    //Master Volume
    x += sliderWidth + spacing;
    masterVolumeLabel.setBounds(x, mixerContentY, sliderWidth, labelHeight);
    masterVolumeSlider.setBounds(x, mixerContentY + labelHeight + 5, sliderWidth, sliderHeight);
    tooltipWindow.setColour(juce::TooltipWindow::backgroundColourId, juce::Colours::darkmagenta);
    tooltipWindow.setColour(juce::TooltipWindow::textColourId, juce::Colours::white);
    tooltipWindow.setColour(juce::TooltipWindow::outlineColourId, juce::Colours::black);
}
void MainComponent::releaseResources()
{
    player1.releaseResources();
    player2.releaseResources();
}
void MainComponent::paint(juce::Graphics& g)
{
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff1a1a1a), 0, 0,
        juce::Colour(0xff252525), 0, getHeight(), false));
    g.fillAll();

    if (!isSingleView)
    {
        const int playerWidth = (getWidth() - 250) / 2;

        // Subtle shadow lines instead of harsh black lines
        g.setColour(juce::Colours::black.withAlpha(0.3f));
        g.drawLine(playerWidth, 0, playerWidth, getHeight(), 1.0f);
        g.drawLine(playerWidth * 2, 0, playerWidth * 2, getHeight(), 1.0f);

        // Optional: Add highlight lines for depth
        g.setColour(juce::Colours::white.withAlpha(0.1f));
        g.drawLine(playerWidth + 1, 0, playerWidth + 1, getHeight(), 1.0f);
        g.drawLine(playerWidth * 2 + 1, 0, playerWidth * 2 + 1, getHeight(), 1.0f);
    }
}