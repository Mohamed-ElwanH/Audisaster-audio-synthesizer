#pragma once					// PlayerGUI.h
#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
	public juce::Button::Listener,
	public juce::Slider::Listener,
	public juce::ListBoxModel,
	//public juce::KeyListener
	public juce::ComboBox::Listener,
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

	PlayerAudio& getAudioPlayer() { return playerAudio; }

	int getNumRows() override;
	void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
	void listBoxItemDoubleClicked(int row, const juce::MouseEvent& e) override;
	void listBoxItemClicked(int row, const juce::MouseEvent& e) override;
	void deleteKeyPressed(int lastRowSelected) override;
	void updateUI();
	void playNextTrack();
	void playPreviousTrack();
	void loadTrack(int index);
	void updateMarkerComboBox();
private:
	PlayerAudio playerAudio;

	bool Paused = true;
	bool isLooping = false;
	bool isMuted = false;
	float savedVolume = 0.5f;
	double loopStartNorm = 0.0;  
	double loopEndNorm = 1.0;   
	bool isDraggingLoopStart = false;
	bool isDraggingLoopEnd = false;
	bool isSegmentLooping = false;
	


	int markerCounter = 1;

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
	//markers
	juce::TextButton AddMarker{ "Add Marker" };
	juce::TextButton clearMarkersButton{ "Clear All" };
	juce::Label timeLabel;

	// Markers using ComboBox
	juce::ComboBox markerComboBox;
	juce::Label markerLabel{ {}, "Jump to Marker:" };

	// Playlist components using ListBox
	juce::ListBox playlistListBox;
	juce::Label playlistLabel{ {}, "Playlist:" };
	juce::TextButton removeTrackButton{ "Remove Track" };
	juce::TextButton clearPlaylistButton{ "Clear Playlist" };

	juce::TextButton addButton{ "Add Track" };
	juce::TextButton nextButton{ "Next" };
	juce::TextButton prevButton{ "Previous" };

	std::unique_ptr<juce::FileChooser> fileChooser;

	std::vector<juce::File> selectedFiles;
	int currentTrackIndex = -1;

	// Event handlers
	void buttonClicked(juce::Button* button) override;
	void sliderValueChanged(juce::Slider* slider) override;
	void comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged) override;

	juce::String formatTime(double seconds);

	juce::Label songTitleLabel;
	juce::Label artistLabel;
	juce::Label formatLabel;
	juce::Label playlistCountLabel;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
