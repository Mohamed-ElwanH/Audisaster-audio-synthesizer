#pragma once					// PlayerGUI.h
#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
	public juce::Button::Listener,
	public juce::Slider::Listener,
	public juce::ListBoxModel
	//public juce::KeyListener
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

	int getNumRows() override;
	void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
	void listBoxItemClicked(int row, const juce::MouseEvent& e) override;
	//void deleteKeyPressed(int lastRowSelected) override;
	//bool keyPressed(const juce::KeyPress& key, juce::Component* originatingComponent) override;

	void playNextTrack();
	void playPreviousTrack();
	void loadTrack(int index);
private:
	PlayerAudio playerAudio;

	bool Paused = true;
	bool isLooping = false;
	bool isMuted = false;
	float savedVolume = 0.5f;
	int markerCounter = 1;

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
	juce::TextButton clearMarkersButton{ "Clear All" };

	juce::ListBox markerListBox;
	juce::Label markerLabel{ {}, "Markers:" };

	juce::TextButton addButton{ "Add Track" };
	juce::TextButton nextButton{ "Next" };
	juce::TextButton prevButton{ "Previous" };
	//void loadTrack(const juce::File& file);

	std::unique_ptr<juce::FileChooser> fileChooser;

	std::vector<juce::File> selectedFiles;
	int currentTrackIndex = -1;

	// Event handlers
	void buttonClicked(juce::Button* button) override;
	void sliderValueChanged(juce::Slider* slider) override;

	juce::String formatTime(double seconds);

	juce::Label songTitleLabel;
	juce::Label artistLabel;
	juce::Label formatLabel;
	juce::Label playlistCountLabel;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
