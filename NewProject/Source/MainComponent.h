#pragma once						// MainComponent.h
#include <JuceHeader.h>
#include "PlayerGUI.h"

class MainComponent : public juce::AudioAppComponent
{
public:
	MainComponent();
	~MainComponent() override;

	void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
	void releaseResources() override;
	void resized() override;
	void paint(juce::Graphics& g) override;

private:
	PlayerGUI player1;
	PlayerGUI player2;
	// Mixer controls
	juce::Slider player1VolumeSlider;
	juce::Slider player2VolumeSlider;
	juce::Slider masterVolumeSlider;

	juce::Label player1VolumeLabel;
	juce::Label player2VolumeLabel;
	juce::Label masterVolumeLabel;

	juce::Label player1TitleLabel;
	juce::Label player2TitleLabel;
	juce::Label mixerTitleLabel;
	bool isSingleView = false;
	float player1Gain = 1.0f;
	float player2Gain = 1.0f;
	float masterGain = 1.0f;
	juce::TooltipWindow tooltipWindow{ this, 1000 };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};