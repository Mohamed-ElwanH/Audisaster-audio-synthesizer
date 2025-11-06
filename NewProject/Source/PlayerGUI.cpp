
#include "PlayerGUI.h"
#include "PlayerAudio.h"


//static juce::String formatTime(double seconds) //formats time in minutes and seconds
//{
//	int totalSeconds = static_cast<int>(seconds);
//	int minutes = totalSeconds / 60;
//	int secs = totalSeconds % 60;
//	return juce::String(minutes) + ":" + juce::String(secs).paddedLeft('0', 2);
//}


//button intailizations 
void PlayerGUI::resized()
{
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


	restartButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	rewindButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	startButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	fastForwardButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	endButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn); ctrlAreaX += btn + spacing;
	stopButton.setBounds(ctrlAreaX, ctrlAreaY, btn, btn);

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
	////center pos
	//int totalTransportWidth = smallButtonWidth + (mediumButtonWidth * 4) + largeButtonWidth + (spacing * 5);
	//x = (totalWidth - totalTransportWidth) / 2; //center

	//// ROW 1: Main Transport
	//loadButton.setBounds(x, transportY, largeButtonWidth, buttonHeight);
	//x += largeButtonWidth + spacing;

	//restartButton.setBounds(x, transportY, smallButtonWidth, buttonHeight);
	//x += smallButtonWidth + spacing;

	//rewindButton.setBounds(x, transportY, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing;

	//startButton.setBounds(x, transportY, largeButtonWidth, buttonHeight);
	//x += largeButtonWidth + spacing;

	//fastForwardButton.setBounds(x, transportY, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing;

	//endButton.setBounds(x, transportY, smallButtonWidth, buttonHeight);
	//x += smallButtonWidth + spacing;

	//stopButton.setBounds(x, transportY, mediumButtonWidth, buttonHeight);

	//currentY += buttonHeight + spacing + 5;

	//// ROW 2: Playback Features
	//y += buttonHeight + spacing + 5;
	//x = margin;

	//loopButton.setBounds(x, y, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing;

	//segmentLoopButton.setBounds(x, y, largeButtonWidth, buttonHeight);
	//x += largeButtonWidth + spacing;

	//muteButton.setBounds(x, y, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing * 2;

	//prevButton.setBounds(x, y, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing;

	//nextButton.setBounds(x, y, mediumButtonWidth, buttonHeight);

	//// ROW 3: Markers & Playlist
	//y += buttonHeight + spacing + 5;
	//x = margin;

	//AddMarker.setBounds(x, y, largeButtonWidth, buttonHeight);
	//x += largeButtonWidth + spacing;

	//clearMarkersButton.setBounds(x, y, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing * 2;

	//addButton.setBounds(x, y, largeButtonWidth, buttonHeight);
	//x += largeButtonWidth + spacing;

	//removeTrackButton.setBounds(x, y, mediumButtonWidth, buttonHeight);
	//x += mediumButtonWidth + spacing;

	//clearPlaylistButton.setBounds(x, y, mediumButtonWidth, buttonHeight);



	//y += sliderHeight + 5;




	//currentY += 25;
	//int halfWidth = availableWidth / 2;

	//y += labelHeight + 3;
	//artistLabel.setBounds(margin, currentY, halfWidth, 20);
	//formatLabel.setBounds(margin + halfWidth, currentY, halfWidth, 20);

	//currentY += 23;

	//y += labelHeight + 3;
	//playlistCountLabel.setBounds(margin, currentY, availableWidth, 20);
	//currentY += 23;
	//// Markers
	//y += labelHeight + 10;
	//markerLabel.setBounds(margin, y, 100, labelHeight);
	//markerComboBox.setBounds(margin + 105, y, 180, 25);

	//// Playlist
	//y += 35;
	//playlistLabel.setBounds(margin, y, 100, labelHeight);

	//y += 25;
	//int playlistHeight = getHeight() - y - margin - 10;
	//playlistListBox.setBounds(margin, y, availableWidth, playlistHeight);
	//
	//y += playlistHeight + 10;
	//removeTrackButton.setBounds(margin, y, 120, 30);
	//clearPlaylistButton.setBounds(margin + 130, y, 120, 30);
	////speedSlider.setBounds(250, y, getWidth() - 270, 30);
	//volumeSlider.setBounds(20, 120, getWidth() - 40, 30);

	//speedSlider.setBounds(margin, currentY, getWidth() - 90, 30); //Makes it stretch with the window width

	const int leftWidth = contentWidth * 0.55;
	const int rightWidth = contentWidth * 0.40;

	playlistListBox.setBounds(margin,currentY,leftWidth,height - currentY - margin);


	int rightX = margin + leftWidth + spacing;
	int rightY = currentY;

	markerComboBox.setBounds(rightX, rightY, rightWidth, rowHeight);
	rightX += rowHeight + spacing;
	//speed
	speedSlider.setBounds(rightX, rightY, rightWidth, rowHeight);
	rightY += rowHeight + 5;
	speedLabel.setBounds(rightX, rightY, rightWidth, labelHeight);
	rightY += labelHeight + spacing;

	//volume
	volumeSlider.setBounds(rightX, rightY, rightWidth, rowHeight);

	//playlist controls 
	int bottomPlsY = height - margin - btn;
	loadButton.setBounds(margin, bottomPlsY, 60, btn);
	addButton.setBounds(margin + 60 + spacing, bottomPlsY, 60, btn);
	removeTrackButton.setBounds(margin + 120 + spacing * 2, bottomPlsY, 80, btn);
	clearPlaylistButton.setBounds(margin + 210 + spacing * 3, bottomPlsY, 80, btn);
}

void PlayerGUI::loadTrack(int index)
{
	if (index < 0 || index >= selectedFiles.size())
		return;
	currentTrackIndex = index;
	const auto& file = selectedFiles[index];

	if (playerAudio.loadFile(file))
	{
		songTitleLabel.setText("Title: " + file.getFileNameWithoutExtension(),
			juce::dontSendNotification);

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

	//so the wave form would be drawn
	DrawWaveform(g);

	if (isSegmentLooping)
	{
		auto sliderBounds = positionSlider.getBounds();
		auto startX = sliderBounds.getX() + loopStartNorm * sliderBounds.getWidth();
		auto endX = sliderBounds.getX() + loopEndNorm * sliderBounds.getWidth();

		juce::Colour darkOverlay = juce::Colours::black.withAlpha(0.4f); //darken loop sarea 
		g.setColour(darkOverlay);
		g.fillRoundedRectangle(
			juce::Rectangle<float>(startX, sliderBounds.getY(), endX - startX, sliderBounds.getHeight()),
			6.0f // corner radius
		);


		float markerWidth = 6.0f;
		float markerCornerRadius = 3.0f;

		// Start marker (A)
		g.setColour(juce::Colours::black);
		g.fillRoundedRectangle(
			juce::Rectangle<float>(startX - markerWidth / 2, sliderBounds.getY(), markerWidth, sliderBounds.getHeight()),
			markerCornerRadius
		);

		// End marker (B)
		g.setColour(juce::Colours::black);
		g.fillRoundedRectangle(
			juce::Rectangle<float>(endX - markerWidth / 2, sliderBounds.getY(), markerWidth, sliderBounds.getHeight()),
			markerCornerRadius
		);



		g.drawRoundedRectangle(
			juce::Rectangle<float>(endX - markerWidth / 2, sliderBounds.getY(), markerWidth, sliderBounds.getHeight()),
			markerCornerRadius,
			1.5f
		);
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
	for (auto* btn : { &loadButton, &startButton , &stopButton , &fastForwardButton , &rewindButton , &muteButton , &loopButton, &restartButton, &endButton, &addButton, &prevButton, &nextButton,&AddMarker,&clearMarkersButton, &removeTrackButton, &clearPlaylistButton,&segmentLoopButton })
	{
		btn->addListener(this);
		addAndMakeVisible(btn);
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
	// Volume slider
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);
	volumeSlider.setValue(1.0);
	volumeSlider.setSliderStyle(juce::Slider::LinearVertical);

	// Marker ComboBox
	markerComboBox.addListener(this);
	markerComboBox.setText("No markers");
	markerComboBox.setEnabled(false);
	addAndMakeVisible(markerComboBox);
	addAndMakeVisible(markerLabel);

	// Playlist ListBox
	playlistListBox.setModel(this);
	playlistListBox.setColour(juce::ListBox::backgroundColourId, juce::Colours::darkgrey);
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


	playerAudio.LoadSession();

	addAndMakeVisible(positionSlider);
	positionSlider.setRange(0.0, 1.0);
	positionSlider.setSliderStyle(juce::Slider::LinearHorizontal);
	positionSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	// when user drags slider (only if paused)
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

}
void PlayerGUI::mouseDown(const juce::MouseEvent& event)
{
	if (!isSegmentLooping) return; // don't react unless segment loop is active

	auto sliderBounds = positionSlider.getBounds();
	auto mouseX = event.position.x - sliderBounds.getX();
	auto norm = juce::jlimit(0.0, 1.0, mouseX / (double)sliderBounds.getWidth());

	if (std::abs(norm - loopStartNorm) < 0.03)
		isDraggingLoopStart = true;
	else if (std::abs(norm - loopEndNorm) < 0.03)
		isDraggingLoopEnd = true;
}

void PlayerGUI::mouseDrag(const juce::MouseEvent& event)
{
	if (!isDraggingLoopStart && !isDraggingLoopEnd)
		return;

	auto sliderBounds = positionSlider.getBounds();
	auto mouseX = event.position.x - sliderBounds.getX();
	auto norm = juce::jlimit(0.0, 1.0, mouseX / (double)sliderBounds.getWidth());

	if (isDraggingLoopStart)
		loopStartNorm = juce::jlimit(0.0, loopEndNorm - 0.01, norm); // keep A < B
	else if (isDraggingLoopEnd)
		loopEndNorm = juce::jlimit(loopStartNorm + 0.01, 1.0, norm);
}

void PlayerGUI::mouseUp(const juce::MouseEvent&)
{
	isDraggingLoopStart = false;
	isDraggingLoopEnd = false;
}

