#include "MainComponent.h"
#include "PlayerGUI.h"
#include "PlayerAudio.h"

MainComponent::MainComponent()
{


	addAndMakeVisible(player1);

	// Add buttons
	

	setSize(500, 250);
	setAudioChannels(0, 2);
	player1.getAudioPlayer().LoadSession();
}

MainComponent::~MainComponent()
{
	player1.getAudioPlayer().SaveSession();
	shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
	player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
	player1.getNextAudioBlock(bufferToFill);
}

void MainComponent::resized()
{
	player1.setBounds(0, 0, getWidth(), getHeight());
}
void MainComponent::releaseResources()
{
	player1.releaseResources();
}







