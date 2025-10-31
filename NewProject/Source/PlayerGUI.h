#pragma once					// PlayerGUI.h
#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
	public juce::Button::Listener,
	public juce::Slider::Listener
{
public:
	PlayerGUI();
	~PlayerGUI() override;

	void resized() override;
	void paint(juce::Graphics& g) override;

	void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
	void releaseResources();


	PlayerAudio& getAudioPlayer() { return playerAudio; }


private:
	PlayerAudio playerAudio;


	bool Paused = true;
	bool isLooping = false;
	bool isMuted = false;
	float savedVolume = 0.5f;


	//GUI elements intializations
	juce::TextButton loadButton{ "Load Files" };
	juce::TextButton startButton{ "||" };
	juce::TextButton stopButton{ "Stop" };
	juce::Slider volumeSlider;
	juce::TextButton rewindButton{ "<< 10sec" };
	juce::TextButton fastForwardButton{ ">> 10sec" };
	juce::TextButton loopButton{ "Loop: Off" };
	juce::TextButton restartButton{ "|<" };
	juce::TextButton endButton{ ">|" };
	//mute
	juce::TextButton muteButton{ "Mute" };
	//markers
	juce::TextButton AddMarker{ "Add Marker" };

	//void loadTrack(const juce::File& file);

	std::unique_ptr<juce::FileChooser> fileChooser;

	// Event handlers
	void buttonClicked(juce::Button* button) override;
	void sliderValueChanged(juce::Slider* slider) override;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
		
};

