#pragma once					// PlayerGUI.h
#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
	public juce::Button::Listener,
	public juce::Slider::Listener,
	public juce::Timer ,
	public juce::MouseListener
{
public:
	PlayerGUI();
	~PlayerGUI() override;

	void resized() override;
	void paint(juce::Graphics& g) override;

	void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
	void releaseResources();
	void timerCallback() override;
	void mouseDown(const juce::MouseEvent& event) override;
	void mouseDrag(const juce::MouseEvent& event) override;
	void mouseUp(const juce::MouseEvent& event) override;


	




private:
	PlayerAudio playerAudio;


	bool Paused = false;
	bool isLooping = false;
	bool isMuted = false;
	float savedVolume = 0.5f;
	double loopStartNorm = 0.0;  
	double loopEndNorm = 1.0;   
	bool isDraggingLoopStart = false;
	bool isDraggingLoopEnd = false;
	bool isSegmentLooping = false;
	




	//GUI elements intializations
	juce::TextButton loadButton{ "Load Files" };
	juce::TextButton startButton{ "||" };
	juce::TextButton stopButton{ "Stop" };
	juce::Slider volumeSlider;

	juce::Slider positionSlider;

	juce::TextButton rewindButton{ "<< 10sec" };
	juce::TextButton fastForwardButton{ ">> 10sec" };
	juce::TextButton loopButton{ "Loop: Off" };
	juce::TextButton restartButton{ "|<" };
	juce::TextButton endButton{ ">|" };
	juce::TextButton segmentLoopButton{ "Segment Loop: Off" };
	//mute
	juce::TextButton muteButton{ "Mute" };
	juce::Label timeLabel;
	
	

	//void loadTrack(const juce::File& file);

	std::unique_ptr<juce::FileChooser> fileChooser;

	// Event handlers
	void buttonClicked(juce::Button* button) override;
	void sliderValueChanged(juce::Slider* slider) override;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
		
};

