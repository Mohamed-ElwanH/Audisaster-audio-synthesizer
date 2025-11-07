
#include "PlayerGUI.h"
#include "PlayerAudio.h"

//static juce::String formatTime(double seconds) //formats time in minutes and seconds
//{
//	int totalSeconds = static_cast<int>(seconds);
//	int minutes = totalSeconds / 60;
//	int secs = totalSeconds % 60;
//	return juce::String(minutes) + ":" + juce::String(secs).paddedLeft('0', 2);
//}
void PlayerGUI::layoutPlaylistControls(juce::Rectangle<int> area)
{
    juce::FlexBox flexBox;
    flexBox.flexDirection = juce::FlexBox::Direction::row;
    flexBox.justifyContent = juce::FlexBox::JustifyContent::flexStart; // Align left
    flexBox.alignItems = juce::FlexBox::AlignItems::center;
    
    // Define the buttons in the order you want them to appear
    juce::Array<juce::Button*> playlistButtons = {
        &loadButton, 
        &addButton, 
        &removeTrackButton, 
        &clearPlaylistButton,
        &toggleButton
    };
    
    // Add each button with consistent sizing
    for (auto* button : playlistButtons)
    {
        flexBox.items.add(juce::FlexItem(*button)
            .withMinWidth(60)   // Reasonable minimum
            .withMaxWidth(80)   // Reasonable maximum  
            .withMinHeight(35)
            .withMaxHeight(35)
            .withMargin(juce::FlexItem::Margin(0, 8, 0, 0))); // spacing between buttons
    }
    
    flexBox.performLayout(area);
}
	void PlayerGUI::layoutTransportControls(juce::Rectangle<int> area)
{
    juce::FlexBox flexBox;
    flexBox.flexDirection = juce::FlexBox::Direction::row;
    flexBox.justifyContent = juce::FlexBox::JustifyContent::center; // Auto-center!
    flexBox.alignItems = juce::FlexBox::AlignItems::center;
    
    // All buttons get equal treatment
    juce::Array<juce::Button*> transportButtons = {
        &restartButton, &rewindButton, &startButton, 
        &fastForwardButton, &endButton, &stopButton
    };
    
    for (auto* button : transportButtons)
    {
        flexBox.items.add(juce::FlexItem(*button)
            .withMinWidth(40).withMaxWidth(40)
            .withMinHeight(40).withMaxHeight(40)
            .withMargin(juce::FlexItem::Margin(0, 8, 0, 0))); // spacing
    }
    
    flexBox.performLayout(area);
}

//button intailizations 
void PlayerGUI::resized()
{
    originalButtonBounds.clear();
	const int margin = 10;
	const int buttonHeight = 35;
	const int sliderHeight = 25;
	const int smallButtonWidth = 50;
	const int mediumButtonWidth = 70;
	const int largeButtonWidth = 90;
	const int spacing = 8;

	const int rowHeight = 30;
	const int labelHeight = 20;
	const int width = getWidth();
	const int height = getHeight();

	const int contentWidth = width - margin * 2;
	int totalWidth = getWidth();
	int totalHeight = getHeight();
	int availableWidth = totalWidth - (2 * margin);

	int currentY = margin;

	int x = margin;
	int y = margin;


	//the area for the waveform
	waveformBounds = juce::Rectangle <int >(margin, margin, availableWidth, 100); //get width so width would equal window width - 40 px
	currentY += 120 + spacing;

	const int timeWidth = 100;
	// Position slider
	positionSlider.setBounds(margin, currentY, contentWidth - timeWidth - spacing, rowHeight);

	//currentY += rowHeight + spacing;
	timeLabel.setBounds(positionSlider.getRight() + spacing, currentY, timeWidth, rowHeight);
	currentY += rowHeight + spacing;



	//audio info

	songTitleLabel.setBounds(margin, currentY, contentWidth, labelHeight);
	currentY += labelHeight;

	artistLabel.setBounds(margin, currentY, contentWidth / 2, labelHeight);

	formatLabel.setBounds(margin + contentWidth / 2 + spacing, currentY, contentWidth / 2 - spacing, labelHeight);
	currentY += labelHeight;
	playlistCountLabel.setBounds(margin, currentY, contentWidth, labelHeight);
	currentY += labelHeight + spacing;


	//improve spacing

	//int transportY = currentY;

	//controls
	const int btn = 40;
	juce::Rectangle<int> controlsArea(margin, currentY, contentWidth, btn);

	int ctrlAreaX = controlsArea.getX();
	int ctrlAreaY = controlsArea.getY();
	    const int btnSize = 40;
	if (isSingleView) 
{
    auto transportArea = juce::Rectangle<int>(margin, currentY, contentWidth, btnSize);
    layoutTransportControls(transportArea);
} 
else
	{
	restartButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	rewindButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	startButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	fastForwardButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	endButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	stopButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn);
	}

	currentY += btn + spacing;


	//secondary controls
	ctrlAreaX = margin;
	loopButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	segmentLoopButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	muteButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	prevButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	nextButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	AddMarker.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;
	clearMarkersButton.setBounds(ctrlAreaX, currentY, btn, btn); ctrlAreaX += btn + spacing;

	currentY += btn + spacing;


	const int leftWidth = contentWidth * 0.55;
	const int rightWidth = contentWidth * 0.40;

	playlistListBox.setBounds(margin,currentY,playlistWidth,height - currentY - margin);

    int rightX = margin + playlistWidth + spacing;
	int rightY = currentY;

	markerComboBox.setBounds(rightX, rightY, rightWidth, rowHeight);
	//rightX += rowHeight + spacing;
	//speed
    rightY += rowHeight + 50;

	speedSlider.setBounds(rightX, rightY, rightWidth, rowHeight);
    rightY += labelHeight + spacing + 10;
	speedLabel.setBounds(rightX, rightY, rightWidth, labelHeight);

rightY += labelHeight + spacing + 20; // Move down past the speed label
volumeSlider.setBounds(rightX, rightY, 60, 150);  	//playlist controls 
	
	int bottomPlsY = height - margin - 35; // Adjust height to match button size
int controlsWidth = 400; // Or calculate based on available space
auto playlistControlsArea = juce::Rectangle<int>(rightX, bottomPlsY, controlsWidth, 35);
layoutPlaylistControls(playlistControlsArea);
	 
}

void PlayerGUI::loadTrack(int index)
{
	if (index < 0 || index >= selectedFiles.size())
		return;
	currentTrackIndex = index;
	const auto& file = selectedFiles[index];

	if (playerAudio.loadFile(file))
	{
		  const auto& metadata = playerAudio.getMetadata();
        
        songTitleLabel.setText("Title: " + metadata.title, juce::dontSendNotification);
        artistLabel.setText("Artist: " + metadata.artist, juce::dontSendNotification);
        
        juce::String formatInfo = metadata.format + " | " + 
                                  juce::String(metadata.bitrate) + " kbps | " +
                                  juce::String(metadata.sampleRate / 1000.0, 1) + " kHz";
        formatLabel.setText(formatInfo, juce::dontSendNotification);


		playlistListBox.updateContent();
		playlistListBox.repaint();

		playlistCountLabel.setText(
			"Playlist: " + juce::String(selectedFiles.size()) + " tracks | Current: " +
			juce::String(currentTrackIndex + 1) + " of " + juce::String(selectedFiles.size()),
			juce::dontSendNotification);
		Paused = false;
		startButton.setImages(icons["pause"].get());


		DBG("Loaded track " + juce::String(currentTrackIndex + 1) + ": " +
			file.getFileName());
	}

}
void PlayerGUI::playNextTrack()
{
	if (selectedFiles.empty())
		return;
	int nextIndex = currentTrackIndex + 1;
	if (nextIndex >= selectedFiles.size())
		nextIndex = 0;
	loadTrack(nextIndex);
}
void PlayerGUI::playPreviousTrack()
{
	if (PlayerGUI::selectedFiles.empty())
		return;

	int prevIndex = currentTrackIndex - 1;

	if (prevIndex < 0)
		prevIndex = selectedFiles.size() - 1;

	loadTrack(prevIndex);
}

void PlayerGUI::updateMarkerComboBox()
{
	markerComboBox.clear();
	const auto& markers = playerAudio.getMarkers();

	if (markers.empty())
	{
		markerComboBox.setText("No markers");
		markerComboBox.setText("Jump to marker...");
	}
	else
	{
		markerComboBox.setEnabled(true);
		for (int i = 0; i < markers.size(); ++i)
		{
			juce::String itemText = markers[i].name + " - " + formatTime(markers[i].position);
			markerComboBox.addItem(itemText, i + 1);
		}
	}
	markerComboBox.setSelectedId(0);
}



void PlayerGUI::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
	playerAudio.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerGUI::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
	playerAudio.getNextAudioBlock(bufferToFill);

	// manually handle looping 
	if (isLooping && playerAudio.hasStreamFinished())
	{
		playerAudio.setPosition(0.0);
		playerAudio.start();
	}
	if (!isLooping && playerAudio.hasStreamFinished())
	{
		playNextTrack();
	}

}

void PlayerGUI::releaseResources()
{
	playerAudio.releaseResources();
}


void PlayerGUI::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colours::transparentBlack);

	
	
    DrawWaveform(g);

}
void PlayerGUI::paintOverChildren(juce::Graphics& g)
{
    auto sliderBounds = positionSlider.getBounds().toFloat();
    
    

    // Then draw the A–B loop overlay ON TOP of the markers
    if (isSegmentLooping)
    {
        auto startX = sliderBounds.getX() + (float)(loopStartNorm * sliderBounds.getWidth());
        auto endX = sliderBounds.getX() + (float)(loopEndNorm * sliderBounds.getWidth());

        g.setColour(juce::Colours::indigo.withAlpha(0.4f));
        g.fillRoundedRectangle({
            startX, sliderBounds.getY(),
            endX - startX, sliderBounds.getHeight() 
        }, 6.0f);

        // A-B loop markers (drawn on top of regular markers)
        const float markerWidth = 5.0f;
        g.setColour(juce::Colours::indigo.brighter());
        g.fillRect(juce::Rectangle<float>(
            startX - markerWidth / 2, sliderBounds.getY(),
            markerWidth, sliderBounds.getHeight()
        ));
        g.fillRect(juce::Rectangle<float>(
            endX - markerWidth / 2, sliderBounds.getY(),
            markerWidth, sliderBounds.getHeight()
        ));
    }
}
std::unique_ptr<juce::Drawable> PlayerGUI::loadIcon(const juce::String& filename)
{
	juce::File iconFile("C:/Icons/" + filename);

	DBG("Looking for icon at: " + iconFile.getFullPathName());

	if (iconFile.existsAsFile())
	{
		DBG("Found: " + filename);
		auto drawable = juce::Drawable::createFromImageFile(iconFile);

		if (drawable)
		{
			drawable->replaceColour(juce::Colours::black, juce::Colours::white);
			return drawable;
		}
	}

	DBG("Icon not found: " + iconFile.getFullPathName());
	return nullptr;
}



void PlayerGUI::updateUI()
{
	playlistListBox.updateContent();
	playlistListBox.repaint();
	updateMarkerComboBox();

	if (!selectedFiles.empty() && currentTrackIndex >= 0)
	{
		playlistCountLabel.setText(
			"Playlist: " + juce::String(selectedFiles.size()) + " tracks | Current: " +
			juce::String(currentTrackIndex + 1) + " of " + juce::String(selectedFiles.size()),
			juce::dontSendNotification);
	}
	else
	{
		playlistCountLabel.setText("Playlist: " + juce::String(selectedFiles.size()) + " tracks",
			juce::dontSendNotification);
	}
}


PlayerGUI::PlayerGUI()
{
	for (auto* btn : { &loadButton, &startButton , &stopButton , &fastForwardButton , &rewindButton , &muteButton , &loopButton, &restartButton, &endButton, &addButton, &prevButton, &nextButton,&AddMarker,&clearMarkersButton, &removeTrackButton, &clearPlaylistButton,&segmentLoopButton, &toggleButton })
	{
		btn->addListener(this);
		addAndMakeVisible(btn);
		btn->addMouseListener(this, false);
		btn->setAlpha(1.0f);



	}
	positionSlider.addMouseListener(this, true);
	icons["play"] = loadIcon("play.png");
	icons["pause"] = loadIcon("pause.png");
	icons["next"] = loadIcon("arrow-right.png");
	icons["prev"] = loadIcon("arrow-left.png");
	icons["stop"] = loadIcon("square.png");
	icons["load"] = loadIcon("file-plus.png");
	icons["add"] = loadIcon("list-plus.png");
	icons["rewind"] = loadIcon("fast-backward.png");
	icons["forward"] = loadIcon("fast-forward.png");
	icons["loop"] = loadIcon("repeat.png");
	icons["mute"] = loadIcon("volume-off.png");
	icons["volume"] = loadIcon("volume-2.png");
	icons["marker"] = loadIcon("bookmark-plus.png");
	icons["trash"] = loadIcon("trash-2.png");
	icons["restart"] = loadIcon("skip-back.png");
	icons["end"] = loadIcon("skip-forward.png");
	icons["segment"] = loadIcon("A-B-loop.png");
	//icons["playlist"] = loadIcon("list.png");
	icons["clear"] = loadIcon("brush-cleaning.png");
	icons["toggle"] = loadIcon("split.png");
	if (icons["play"])
	{
		startButton.setImages(icons["play"].get());
		startButton.setButtonText("");
	}

	if (icons["next"])
	{
		nextButton.setImages(icons["next"].get());
		nextButton.setButtonText("");
	}

	if (icons["prev"])
	{
		prevButton.setImages(icons["prev"].get());
		prevButton.setButtonText("");
	}

	if (icons["stop"])
	{
		stopButton.setImages(icons["stop"].get());
		stopButton.setButtonText("");
	}

	if (icons["load"])
	{
		loadButton.setImages(icons["load"].get());
		loadButton.setButtonText("");
	}

	if (icons["add"])
	{
		addButton.setImages(icons["add"].get());
		addButton.setButtonText("");
	}

	if (icons["rewind"])
	{
		rewindButton.setImages(icons["rewind"].get());
		rewindButton.setButtonText("");
	}

	if (icons["forward"])
	{
		fastForwardButton.setImages(icons["forward"].get());
		fastForwardButton.setButtonText("");
	}

	if (icons["loop"])
	{
		loopButton.setImages(icons["loop"].get());
		loopButton.setButtonText("");
	}

	if (icons["mute"])
	{
		muteButton.setImages(icons["mute"].get());
		muteButton.setButtonText("");
	}

	if (icons["marker"])
	{
		AddMarker.setImages(icons["marker"].get());
		AddMarker.setButtonText("");
	}

	if (icons["trash"])
	{
		clearMarkersButton.setImages(icons["trash"].get());
		clearMarkersButton.setButtonText("");
	}

	if (icons["restart"])
	{
		restartButton.setImages(icons["restart"].get());
		restartButton.setButtonText("");
	}

	if (icons["end"])
	{
		endButton.setImages(icons["end"].get());
		endButton.setButtonText("");
	}

	if (icons["segment"])
	{
		segmentLoopButton.setImages(icons["segment"].get());
		segmentLoopButton.setButtonText("");
	}

	if (icons["trash"])
	{
		removeTrackButton.setImages(icons["trash"].get());
		removeTrackButton.setButtonText("");
	}

	if (icons["clear"])
	{
		clearPlaylistButton.setImages(icons["clear"].get());
		clearPlaylistButton.setButtonText("");
	}
	if (icons["toggle"])
	{
		toggleButton.setImages(icons["toggle"].get());
		toggleButton.setButtonText("");
	}
	// Volume slider
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);
	volumeSlider.setValue(1.0);
	volumeSlider.setSliderStyle(juce::Slider::LinearVertical);
volumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
	// Marker ComboBox
	markerComboBox.addListener(this);
	markerComboBox.setText("No markers");
	markerComboBox.setEnabled(false);
	addAndMakeVisible(markerComboBox);
	addAndMakeVisible(markerLabel);

	// Playlist ListBox
	playlistListBox.setModel(this);
	playlistListBox.setColour(juce::ListBox::backgroundColourId, juce::Colours::black);
	playlistListBox.setRowHeight(25);
	addAndMakeVisible(playlistListBox);
	addAndMakeVisible(playlistLabel);

	songTitleLabel.setText("Title: No file loaded", juce::dontSendNotification);
	songTitleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
	addAndMakeVisible(songTitleLabel);

	artistLabel.setText("Artist: Unknown", juce::dontSendNotification);
	addAndMakeVisible(artistLabel);

	formatLabel.setText("Format: None", juce::dontSendNotification);
	addAndMakeVisible(formatLabel);

	playlistCountLabel.setText("Playlist: 0 tracks", juce::dontSendNotification);
	addAndMakeVisible(playlistCountLabel);
	// Position slider - indigo theme
	  positionSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff6a0dad));
    positionSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff4b0082));
    positionSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff2d2d2d));
    
    // Volume slider - indigo theme  
    volumeSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff6a0dad));
    volumeSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff4b0082));
    volumeSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff2d2d2d));
    
    // Speed slider - indigo theme
    speedSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff6a0dad));
    speedSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff4b0082));
    
    playlistListBox.setColour(juce::ListBox::backgroundColourId, juce::Colour(0xff1e1e1e));

	playerAudio.LoadSession();

	addAndMakeVisible(positionSlider);

	positionSlider.setRange(0.0, 1.0);
	positionSlider.setSliderStyle(juce::Slider::LinearHorizontal);
	positionSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	// when user drags slider (only if paused)
addAndMakeVisible(toggleButton);
toggleButton.onClick = [this]()
{
    if (onToggleView)
        onToggleView();  // Tell MainComponent we were clicked
};
	positionSlider.onValueChange = [this]()
		{
			double total = playerAudio.getLengthInSeconds();
			if (total > 0.0 && positionSlider.isMouseButtonDown()) // only while dragging
			{
				double current = positionSlider.getValue() * total;
				timeLabel.setText(
					formatTime(current) + " / " + formatTime(total),
					juce::dontSendNotification
				);
			}
		};

	// Actually seek when user releases the mouse
	positionSlider.onDragEnd = [this]()
		{
			double total = playerAudio.getLengthInSeconds();
			if (total > 0.0)
			{
				double newPos = positionSlider.getValue() * total;
				playerAudio.setPosition(newPos);
			}
		};

	addAndMakeVisible(timeLabel);
	timeLabel.setText("00 : 00", juce::dontSendNotification);
	timeLabel.setJustificationType(juce::Justification::centred);
	timeLabel.setColour(juce::Label::textColourId, juce::Colours::white);


	// update slider every 0.1 sec
	startTimer(100);


	//Speed slider
	speedSlider.setRange(0.5, 2.0);
	speedSlider.setCentrePosition(5, 5);
	speedSlider.setValue(1.0);
	speedSlider.addListener(this);
	addAndMakeVisible(speedSlider);





	//label to show the speed 
	speedLabel.setText("Speed", juce::dontSendNotification);
	speedLabel.attachToComponent(&speedSlider, true);
	addAndMakeVisible(speedLabel);


loadButton.setTooltip("Load an audio file (WAV or MP3)");
addButton.setTooltip("Add track(s) to the playlist");
removeTrackButton.setTooltip("Remove the selected track from the playlist");
clearPlaylistButton.setTooltip("Clear all tracks from the playlist");

startButton.setTooltip("Play / Pause the current track");
stopButton.setTooltip("Stop playback and reset position");
rewindButton.setTooltip("Rewind 10 seconds");
fastForwardButton.setTooltip("Skip forward 10 seconds");
restartButton.setTooltip("Restart track from the beginning");
endButton.setTooltip("Jump to the end of the track");

loopButton.setTooltip("Toggle looping of the current track");
segmentLoopButton.setTooltip("Enable A-B segment looping mode");
muteButton.setTooltip("Mute or unmute audio output");
AddMarker.setTooltip("Add a playback marker at the current position");
clearMarkersButton.setTooltip("Remove all markers");

prevButton.setTooltip("Play previous track");
nextButton.setTooltip("Play next track");
toggleButton.setTooltip("Toggle single player view / dual player view");
speedSlider.setTooltip("Adjust playback speed (0.5x – 2x)");
volumeSlider.setTooltip("Adjust track volume");
markerComboBox.setTooltip("Jump to a saved marker");


}


PlayerGUI::~PlayerGUI()
{
	playlistListBox.setModel(nullptr);
}


//button clicking 
void PlayerGUI::buttonClicked(juce::Button* button)
{
	if (button == &loadButton)
	{
		juce::FileChooser

			chooser("Select audio files...",
				juce::File{
				},
				"*.wav;*.mp3");

		fileChooser = std::make_unique < juce::FileChooser >(
			"Select an audio file...",
			juce::File{
			},
			"*.wav;*.mp3");

		fileChooser->launchAsync(
			juce::FileBrowserComponent::openMode |
			juce::FileBrowserComponent::canSelectFiles |
			juce::FileBrowserComponent::canSelectMultipleItems,
			[this]

			(

				const juce::FileChooser& fc)
			{
				auto files = fc.getResults();
				selectedFiles.clear(); // Clear existing playlist
				playerAudio.clearMarkers(); // Clear markers when loading new file
				markerCounter = 1;
				updateMarkerComboBox();
				for (

					const auto& file : files)
				{
					if (file.existsAsFile())
					{
						selectedFiles.push_back(file);
						LoadWaveform(file); //for the waveform


					}
				}
				playlistListBox.updateContent();

				if (!selectedFiles.empty())
				{
					loadTrack(0);
				}
				else
				{
					playlistCountLabel.setText("Playlist: 0 tracks", juce::dontSendNotification);
					songTitleLabel.setText("Title: No file loaded", juce::dontSendNotification);
				}


				playlistCountLabel.setText(
					"Playlist: " + juce::String(selectedFiles.size()) + " tracks",
					juce::dontSendNotification);
				Paused = false;
				startButton.setButtonText("||");
				startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
			});

	}
	if (button == &addButton)
	{
		fileChooser = std::make_unique < juce::FileChooser >(
			"Select audio files...",
			juce::File{
			},
			"*.wav;*.mp3",
			true
			);

		fileChooser->launchAsync(
			juce::FileBrowserComponent::openMode |
			juce::FileBrowserComponent::canSelectFiles |
			juce::FileBrowserComponent::canSelectMultipleItems, [this]

			(

				const juce::FileChooser& fc)
			{
				auto files = fc.getResults();
				int previousSize = selectedFiles.size();

				for (auto& file : files)
				{
					if (file.existsAsFile())
						selectedFiles.push_back(file);
				}
				playlistListBox.updateContent();

				if (previousSize == 0 && !selectedFiles.empty())
				{
					loadTrack(0);
				}
				playlistCountLabel.setText(
					"Playlist: " + juce::String(selectedFiles.size()) + " tracks",
					juce::dontSendNotification);

				DBG("Added " + juce::String(files.size()) + " file(s). Total: " +
					juce::String(selectedFiles.size()));
			});
	}
	if (button == &prevButton)
	{
		playPreviousTrack();
	}
	if (button == &nextButton)
	{
		playNextTrack();
	}
	if (button == &startButton)
	{
		Paused = !Paused;

		if (Paused)
		{
			startButton.setImages(icons["play"].get());
			playerAudio.stop();

		}
		else
		{
			startButton.setImages(icons["pause"].get());
			playerAudio.start();
		}
	}

	if (button == &stopButton)
	{
		playerAudio.stop();
		playerAudio.setPosition(0.0);
		Paused = true;
		startButton.setImages(icons["play"].get());

	}

	if (button == &fastForwardButton)
	{
		double position = playerAudio.getCurrentPosition();
		position += 10.0;
		playerAudio.setPosition(position);
	}
	if (button == &rewindButton)
	{
		double position = playerAudio.getCurrentPosition();
		position += -10.0;

		if (position <= 0.0)
		{
			position = 0.0;
			playerAudio.setPosition(position);
		}
		else
		{
			playerAudio.setPosition(position);
		}
	}
	if (button == &endButton)
	{
		playerAudio.setPosition(playerAudio.getLengthInSeconds());

	}

	if (button == &muteButton)
	{
		isMuted = !isMuted;

		if (isMuted)
		{
			muteButton.setImages(icons["mute"].get());
			savedVolume = playerAudio.getCurrentGain();  // Save current gain
			playerAudio.setGain(0.0f);  // Mute
		}
		else
		{
			muteButton.setImages(icons["volume"].get());
			playerAudio.setGain(savedVolume);  // Restore volume
		}
	}
	if (button == &restartButton)
	{
		playerAudio.setPosition(0.0);
		playerAudio.start();
		Paused = false;
		startButton.setImages(icons["pause"].get());


	}
	if (button == &loopButton)
	{
		// toggle the loop state 
		isLooping = !isLooping;

		// update the button UI
		if (isLooping)
		{
			loopButton.setButtonText("Loop: On");
			loopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
		}
		else
		{
			loopButton.setButtonText("Loop: Off");
			loopButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff323e44));
		}
	}
	if (button == &AddMarker)
	{
		double currentPosition = playerAudio.getCurrentPosition();
		juce::String markerName = "Marker " + juce::String(markerCounter++);
		playerAudio.addMarker(currentPosition, markerName);
		updateMarkerComboBox();
	}
	if (button == &clearMarkersButton)
	{
		playerAudio.clearMarkers();
		markerCounter = 1;
		updateMarkerComboBox();
	}
	if (button == &removeTrackButton)
	{
		int selectedRow = playlistListBox.getSelectedRow();
		if (selectedRow >= 0 && selectedRow < selectedFiles.size())
		{
			selectedFiles.erase(selectedFiles.begin() + selectedRow);

			if (currentTrackIndex > selectedRow)
				currentTrackIndex--;
			else if (currentTrackIndex == selectedRow)
			{
				if (currentTrackIndex >= selectedFiles.size())
					currentTrackIndex = selectedFiles.size() - 1;

				if (!selectedFiles.empty())
					loadTrack(currentTrackIndex);
				else
				{
					playerAudio.stop();
					songTitleLabel.setText("Title: No file loaded", juce::dontSendNotification);
				}
			}

			playlistListBox.updateContent();
			playlistCountLabel.setText(
				"Playlist: " + juce::String(selectedFiles.size()) + " tracks",
				juce::dontSendNotification);
		}
	}
	if (button == &clearPlaylistButton)
	{
		selectedFiles.clear();
		currentTrackIndex = -1;
		playerAudio.stop();
		playerAudio.clearMarkers();
		markerCounter = 1;
		updateMarkerComboBox();
		playlistListBox.updateContent();
		songTitleLabel.setText("Title: No file loaded", juce::dontSendNotification);
		playlistCountLabel.setText("Playlist: 0 tracks", juce::dontSendNotification);
		Paused = true;
		startButton.setImages(icons["play"].get());

	}

	//if (isLooping)
	//{
	//    loopButton.setButtonText("Loop: On");
	//    loopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
	//}
	//else
	//{
	//    loopButton.setButtonText("Loop: Off");
	//    loopButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff323e44));
	//}

	if (button == &segmentLoopButton)
	{
		isSegmentLooping = !isSegmentLooping;

		if (isSegmentLooping)
		{
			segmentLoopButton.setButtonText("Segment Loop: On");
			segmentLoopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
		}
		else
		{
			segmentLoopButton.setButtonText("Segment Loop: Off");
			segmentLoopButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff323e44));
		}

		repaint(); // update slider markers
	}
}


void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
	if (slider == &volumeSlider)
		playerAudio.setGain((float)slider->getValue());

	if (slider == &speedSlider)
	{
		playerAudio.setPlaybackSpeed((float)slider->getValue());
	}
}


//draw actual waveform
void PlayerGUI::DrawWaveform(juce::Graphics& graph)
{
	if (waveformData.empty())
	{
		return;
	}

	//background
	graph.setColour(juce::Colours::black);
	graph.fillRect(waveformBounds);

	//border around it 
	graph.setColour(juce::Colours::skyblue);
	graph.drawRect(waveformBounds, 1);

	//draw the waveform
	graph.setColour(juce::Colours::white);

	int numSamples = (int)waveformData.size(); //break it to samples 
	float width = (float)waveformBounds.getWidth();
	float height = (float)waveformBounds.getHeight();
	float centerY = waveformBounds.getY() + height / 2.0f;

	juce::Path waveformPath;//for line drawing
	bool atFirsPoint = true;

	//draw each point
	for (int i = 0; i < numSamples; i++)
	{
		float x = waveformBounds.getX() + (i / (float)numSamples) * width; //calc horizontal position for each waveform
		/*what prcnt are we through the waveform?
		 *width to convert it to px*/


		float y = centerY - waveformData[i] * (height / 2.0f) * 0.9f;
		/*calc the vertical pos and scale it to half the box height*/

		if (atFirsPoint)
		{
			waveformPath.startNewSubPath(x, y); //start drawin the first time from this point
			atFirsPoint = false;
		}
		else
		{
			waveformPath.lineTo(x, y); //continue drawing to the next point
		}
	}
	graph.strokePath(waveformPath, juce::PathStrokeType(1.0f));//draw the wave form path on screen with a line thickness 1.0f;

	 const auto& markers = playerAudio.getMarkers();
    double totalLength = playerAudio.getLengthInSeconds();
    
    if (totalLength > 0.0)
    {
        for (const auto& marker : markers)
        {
            float markerX = waveformBounds.getX() + (float)(marker.position / totalLength) * width;
            
            // Draw vertical line through waveform
            graph.setColour(juce::Colours::indigo);
            graph.drawLine(markerX, waveformBounds.getY(), markerX, waveformBounds.getBottom(), 2.0f);
            
            // Draw marker label at top
            graph.setColour(juce::Colours::white);
            graph.setFont(juce::Font(12.0f, juce::Font::bold));
            graph.drawText(marker.name, 
                          juce::Rectangle<int>(markerX - 30, waveformBounds.getY() - 20, 60, 20),
                          juce::Justification::centred, true);
        }
		}
	//the line that shows tthe pos
	double length = playerAudio.getLengthInSeconds();
	if (length > 0.0)
	{
		double currentPos = playerAudio.getCurrentPosition();
		float linePosX = waveformBounds.getX() + (float)(currentPos / length) * width;

		graph.setColour(juce::Colours::skyblue);
		graph.drawLine(linePosX, (float)waveformBounds.getY(), linePosX, (float)(waveformBounds.getY() + height), 3.0f);
	}

}
void PlayerGUI::LoadWaveform(const juce::File& fileWave)
{
	waveformData.clear();
	if (!fileWave.existsAsFile())
	{
		return;
	}
	juce::AudioFormatManager manager;
	manager.registerBasicFormats();

	std::unique_ptr < juce::AudioFormatReader> reader(manager.createReaderFor(fileWave));//create reader for the file
	if (reader != nullptr)
	{
		const int numSamplesOnDisplay = 1000;
		auto numSamples = reader->lengthInSamples;
		auto numChannels = reader->numChannels;
		int samplesPerPixel = juce::jmax(1, (int)(numSamples / numSamplesOnDisplay));//how many audio samples each display point represents
		juce::AudioBuffer<float> buffer(numChannels, samplesPerPixel);//hold one chunk of audio at a time in a temp buffer

		for (int i = 0;i < numSamplesOnDisplay; i++)
		{
			auto startSample = i * samplesPerPixel;//Calculate starting position

			if (startSample < numSamples)
			{
				reader->read(&buffer, 0, samplesPerPixel, startSample, true, true); //read from startsample to samplesPerPixel
				float peak = 0.0f;

				for (int channel = 0; channel < numChannels; channel++)
				{
					auto* channelData = buffer.getReadPointer(channel); //pointer to the data of this channel
					for (int sample = 0;sample < samplesPerPixel;sample++)
					{
						peak = juce::jmax(peak, abs(channelData[sample]));//get the largest peak between eac h channel
					}
				}
				waveformData.push_back(peak);
			}
		}
	}
	repaint(); //to update
}


void PlayerGUI::comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged)
{
	if (comboBoxThatHasChanged == &markerComboBox)
	{
		int selectedId = markerComboBox.getSelectedId();
		if (selectedId > 0)
		{
			const auto& markers = playerAudio.getMarkers();
			int markerIndex = selectedId - 1;

			if (markerIndex < markers.size())
			{
				playerAudio.setPosition(markers[markerIndex].position);

				if (Paused)
				{
					playerAudio.start();
					Paused = false;
					startButton.setButtonText("||");
					startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
				}
				if (markerComboBox.getSelectedId() != 0)
				{

					juce::MessageManager::callAsync([this]() {
						markerComboBox.setSelectedId(0, juce::dontSendNotification);
						});
				}

			}
		}
	}
}
// ListBoxModel implementation for playlist
int PlayerGUI::getNumRows()
{
	return selectedFiles.size();
}
 
void PlayerGUI::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
	if (rowNumber == currentTrackIndex)
		g.fillAll(juce::Colours::lightgreen); // Currently playing = green
	else if (rowIsSelected)
		g.fillAll(juce::Colours::lightblue); // Selected = blue
	else
		g.fillAll(juce::Colours::white);

	g.setColour(juce::Colours::black);

	if (rowNumber < selectedFiles.size())
	{
		juce::String trackNumber = juce::String(rowNumber + 1) + ". ";
		juce::String fileName = selectedFiles[rowNumber].getFileNameWithoutExtension();
		juce::String text = trackNumber + fileName;

		g.drawText(text, 5, 0, width - 10, height, juce::Justification::centredLeft, true);
	}
}

void PlayerGUI::listBoxItemClicked(int row, const juce::MouseEvent&)
{
}

void PlayerGUI::listBoxItemDoubleClicked(int row, const juce::MouseEvent&)
{
	if
		(row >= 0 && row < selectedFiles.size())
	{
		loadTrack(row);
	}
}

void PlayerGUI::deleteKeyPressed(int lastRowSelected)
{
	if (lastRowSelected >= 0 && lastRowSelected < selectedFiles.size())
	{
		selectedFiles.erase(selectedFiles.begin() + lastRowSelected);

		if (currentTrackIndex > lastRowSelected)
			currentTrackIndex--;
		else if (currentTrackIndex == lastRowSelected)
		{
			if (currentTrackIndex >= selectedFiles.size())
				currentTrackIndex = selectedFiles.size() - 1;

			if (!selectedFiles.empty())
				loadTrack(currentTrackIndex);
		}

		playlistListBox.updateContent();
		playlistCountLabel.setText(
			"Playlist: " + juce::String(selectedFiles.size()) + " tracks",
			juce::dontSendNotification);
	}
}

juce::String PlayerGUI::formatTime(double seconds)
{
	int mins = (int)seconds / 60;
	int secs = (int)seconds % 60;
	return juce::String::formatted("%d:%02d", mins, secs);
}


void PlayerGUI::timerCallback()
{
	repaint(); //to update every 30ms
	double current = playerAudio.getCurrentPosition();
	double total = playerAudio.getLengthInSeconds();

	if (total > 0.0)
	{
		// Don’t fight the user while dragging
		if (!positionSlider.isMouseButtonDown())
		{
			positionSlider.setValue(current / total, juce::dontSendNotification);
			timeLabel.setText(
				formatTime(current) + " / " + formatTime(total),
				juce::dontSendNotification
			);
		}
	}
	if (isSegmentLooping)
	{
		double currentNorm = playerAudio.getCurrentPosition() / playerAudio.getLengthInSeconds();

		if (currentNorm >= loopEndNorm && loopEndNorm > loopStartNorm)
		{
			double newPos = loopStartNorm * playerAudio.getLengthInSeconds();
			playerAudio.setPosition(newPos);
		}
	}

}void PlayerGUI::mouseDown(const juce::MouseEvent& event)
{
	
	const auto& markers = playerAudio.getMarkers();
    if (!markers.empty() && waveformBounds.contains(event.getPosition()))
    {
        double totalLength = playerAudio.getLengthInSeconds();
        if (totalLength > 0.0)
        {
            auto mouseX = event.position.x;
            float waveformWidth = (float)waveformBounds.getWidth();
            
            // Check if click is on any marker
            for (const auto& marker : markers)
            {
                float markerX = waveformBounds.getX() + (float)(marker.position / totalLength) * waveformWidth;
                
                // Check if click is within 5 pixels of the marker
                if (std::abs(mouseX - markerX) < 5.0f)
                {
                    // Jump to this marker position
                    playerAudio.setPosition(marker.position);
                    
                    // Start playback if paused
                    if (Paused)
                    {
                        playerAudio.start();
                        Paused = false;
                        startButton.setImages(icons["pause"].get());
                    }
                    return; // Exit after handling marker click
                }
            }
        }
    }

    // --- Segment loop dragging ---
    if (isSegmentLooping)
    {
        auto sliderBounds = positionSlider.getBounds();
        auto mouseX = event.position.x - sliderBounds.getX();
         auto norm = juce::jlimit(0.0, 1.0, mouseX / (double)sliderBounds.getWidth());
        
        // Calculate the visual marker width in normalized units (matches the 5px visual width)
        const float markerWidthNorm = 5.0f / (float)sliderBounds.getWidth();
        
        // Check if mouse is near the start marker (A)
        if (std::abs(norm - loopStartNorm) < markerWidthNorm / 2.0f)
            isDraggingLoopStart = true;
        // Check if mouse is near the end marker (B)  
        else if (std::abs(norm - loopEndNorm) < markerWidthNorm / 2.0f)
            isDraggingLoopEnd = true;
    }

    // --- Playlist resizing ---
    auto resizeZone = playlistListBox.getRight(); // right edge of playlist
    if (std::abs(event.position.x - resizeZone) < 5) // clicked near edge?
        resizingPlaylist = true;
}

void PlayerGUI::mouseDrag(const juce::MouseEvent& event)
{
    // --- Segment loop dragging ---
    if (isDraggingLoopStart || isDraggingLoopEnd)
    {
        auto sliderBounds = positionSlider.getBounds();
        auto mouseX = event.position.x - sliderBounds.getX();
        auto norm = juce::jlimit(0.0, 1.0, mouseX / (double)sliderBounds.getWidth());

        if (isDraggingLoopStart)
            loopStartNorm = juce::jlimit(0.0, loopEndNorm - 0.01, norm); // keep A < B
        else if (isDraggingLoopEnd)
            loopEndNorm = juce::jlimit(loopStartNorm + 0.01, 1.0, norm);

        repaint(); // visually update loop region while dragging
    }

    // --- Playlist resizing ---
    if (resizingPlaylist)
    {
        int newWidth = event.position.x - playlistListBox.getX();

        // Clamp to reasonable limits (prevents it from overlapping or disappearing)
        playlistWidth = juce::jlimit(150, getWidth() - 150, newWidth);

        playlistListBox.setSize(newWidth, playlistListBox.getHeight());
        resized(); // reposition other components based on new size
        repaint();
    }
}
void PlayerGUI::mouseMove(const juce::MouseEvent& event)
{
    auto resizeZone = playlistListBox.getRight();
    if (std::abs(event.position.x - resizeZone) < 5)
        setMouseCursor(juce::MouseCursor::LeftRightResizeCursor);
    else
        setMouseCursor(juce::MouseCursor::NormalCursor);
}

void PlayerGUI::mouseUp(const juce::MouseEvent&)
{
    isDraggingLoopStart = false;
    isDraggingLoopEnd = false;
    resizingPlaylist = false;
}
void PlayerGUI::mouseEnter(const juce::MouseEvent& event)
{ 
	if (auto* btn = dynamic_cast<juce::Button*>(event.eventComponent))
    {
        // record the original bounds the first time we see this button
        if (!originalButtonBounds.count(btn))
            originalButtonBounds[btn] = btn->getBounds();

        animator.cancelAnimation(btn, false);

        auto original = originalButtonBounds[btn];
        auto expanded = original.expanded(4);

        animator.animateComponent(btn, expanded, 1.0f, 120, false, 0.3, 0.8);

        //juce::Timer::callAfterDelay(200, [this, btn, original]()
        //{
        //    animator.cancelAnimation(btn, false);
        //    animator.animateComponent(btn, original, 1.0f, 120, false, 0.3, 0.8);
        //});
    }
}

void PlayerGUI::mouseExit(const juce::MouseEvent& event)
{
  if (auto* btn = dynamic_cast<juce::Button*>(event.eventComponent))
    {
        animator.cancelAnimation(btn, false);

        auto it = originalButtonBounds.find(btn);
        auto original = (it != originalButtonBounds.end())
                        ? it->second
                        : btn->getBounds(); // fallback

        animator.animateComponent(btn, original, 0.88f, 120, false, 0.3, 0.8);
    }
}


