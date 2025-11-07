#pragma once					// PlayerGUI.h
#include	<JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
	public juce::Button::Listener,
	public juce::ListBoxModel,
	//public juce::KeyListener
	public juce::ComboBox::Listener,
	public juce::Timer,
	public juce::MouseListener,
	public juce::Slider::Listener
{
public:
	PlayerGUI();
	~PlayerGUI() override;

	void resized() override;
	void paint(juce::Graphics& g) override;
	void layoutTransportControls(juce::Rectangle<int> area);
	void layoutPlaylistControls(juce::Rectangle<int> area);
	void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
	void releaseResources();
	void timerCallback() override;
	void mouseDown(const juce::MouseEvent& event) override;
	void mouseDrag(const juce::MouseEvent& event) override;
	void mouseUp(const juce::MouseEvent& event) override;
	void mouseMove(const juce::MouseEvent& event) override;
	void mouseExit(const juce::MouseEvent& event) override;
	void mouseEnter(const juce::MouseEvent& event) override;
	void  sliderValueChanged(juce::Slider* slider);
	PlayerAudio& getAudioPlayer() { return playerAudio; }
	std::function<void()> onToggleView;  // callback to MainComponent
	void paintOverChildren(juce::Graphics& g) override;
	void setSingleView(bool singleView) {
		isSingleView = singleView;
		resized(); // Trigger relayout
	}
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
	int playlistWidth = 250;
	bool Paused = true;
	bool isLooping = false;
	bool isMuted = false;
	float savedVolume = 0.5f;
	double loopStartNorm = 0.0;
	double loopEndNorm = 1.0;
	bool isDraggingLoopStart = false;
	bool isDraggingLoopEnd = false;
	bool isSegmentLooping = false;
	bool resizingPlaylist = true;

	int markerCounter = 1;

	//GUI elements intializations
	juce::DrawableButton loadButton{ "Load Files", juce::DrawableButton::ImageFitted };
	juce::DrawableButton startButton{ "Start", juce::DrawableButton::ImageFitted };
	juce::DrawableButton stopButton{ "Stop", juce::DrawableButton::ImageFitted };
	juce::DrawableButton rewindButton{ "Rewind", juce::DrawableButton::ImageFitted };
	juce::DrawableButton fastForwardButton{ "Forward", juce::DrawableButton::ImageFitted };
	juce::DrawableButton loopButton{ "Loop", juce::DrawableButton::ImageFitted };
	juce::DrawableButton restartButton{ "Restart", juce::DrawableButton::ImageFitted };
	juce::DrawableButton endButton{ "End", juce::DrawableButton::ImageFitted };
	juce::DrawableButton segmentLoopButton{ "Segment", juce::DrawableButton::ImageFitted };
	juce::DrawableButton muteButton{ "Mute", juce::DrawableButton::ImageFitted };
	juce::DrawableButton AddMarker{ "Add Marker", juce::DrawableButton::ImageFitted };
	juce::DrawableButton clearMarkersButton{ "Clear All", juce::DrawableButton::ImageFitted };
	juce::DrawableButton removeTrackButton{ "Remove", juce::DrawableButton::ImageFitted };
	juce::DrawableButton clearPlaylistButton{ "Clear", juce::DrawableButton::ImageFitted };
	juce::DrawableButton addButton{ "Add Track", juce::DrawableButton::ImageFitted };
	juce::DrawableButton nextButton{ "Next", juce::DrawableButton::ImageFitted };
	juce::DrawableButton prevButton{ "Previous", juce::DrawableButton::ImageFitted };
	juce::DrawableButton toggleButton{ "Toggle", juce::DrawableButton::ImageFitted };
	juce::Slider volumeSlider;

	juce::Slider positionSlider;
	juce::TextButton toggleViewButton{ "Toggle View" };
	/*juce::TextButton rewindButton{ "<< 10sec" };
	juce::TextButton fastForwardButton{ ">> 10sec" };
	juce::TextButton loopButton{ "Loop: Off" };
	juce::TextButton restartButton{ "|<" };
	juce::TextButton endButton{ ">|" };
	juce::TextButton segmentLoopButton{ "Segment Loop: Off" };*/
	//mute
	/*juce::TextButton muteButton{ "Mute" };*/
	//markers
	juce::Label timeLabel;
	/*juce::TextButton AddMarker{ "Add Marker" };
	juce::TextButton clearMarkersButton{ "Clear All" };*/

	// Markers using ComboBox
	juce::ComboBox markerComboBox;
	juce::Label markerLabel{ {}, "Jump to Marker:" };

	// Playlist components using ListBox
	juce::ListBox playlistListBox;
	juce::Label playlistLabel{ {}, "Playlist:" };
	/*juce::TextButton removeTrackButton{ "Remove Track" };
	juce::TextButton clearPlaylistButton{ "Clear Playlist" };

	juce::TextButton addButton{ "Add Track" };
	juce::TextButton nextButton{ "Next" };
	juce::TextButton prevButton{ "Previous" };*/
	//void loadTrack(const juce::File& file);
	juce::Slider speedSlider;
	juce::Label speedLabel;
	std::unique_ptr<juce::FileChooser> fileChooser;
	std::unordered_map<juce::Button*, juce::Rectangle<int>> originalButtonBounds;
	bool isSingleView = false;
	//for the waveform
	std::vector<float> waveformData;
	juce::Rectangle<int> waveformBounds;
	juce::ComponentAnimator animator;
	//helper functions for waveform
	void LoadWaveform(const juce::File& file);
	void DrawWaveform(juce::Graphics& graph);

	std::vector<juce::File> selectedFiles;
	int currentTrackIndex = -1;

	// Event handlers
	void buttonClicked(juce::Button* button) override;
	void comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged) override;

	juce::String formatTime(double seconds);

	juce::Label songTitleLabel;
	juce::Label artistLabel;
	juce::Label formatLabel;
	juce::Label playlistCountLabel;
	std::map<juce::String, std::unique_ptr<juce::Drawable>> icons;
	std::unique_ptr<juce::Drawable> loadIcon(const juce::String& filename);
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
