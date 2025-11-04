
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
    int y = 20;
    loadButton.setBounds(20, y, 100, 40);
    restartButton.setBounds(130, y, 60, 40);
    rewindButton.setBounds(200, y, 80, 40);
    startButton.setBounds(290, y, 60, 40);
    fastForwardButton.setBounds(360, y, 80, 40);
    endButton.setBounds(450, y, 60, 40);
    stopButton.setBounds(520, y, 80, 40);
		
    
    y = 70;
    loopButton.setBounds(20, y, 100, 40);
    muteButton.setBounds(130, y, 100, 40);
    addButton.setBounds(230, y, 100, 40);
    prevButton.setBounds(330, y, 100, 40);
    nextButton.setBounds(430, y, 100, 40);
    songTitleLabel.setBounds(20, 160, getWidth() - 40, 25);
    artistLabel.setBounds(20, 190, getWidth() - 40, 25);
    formatLabel.setBounds(20, 220, getWidth() - 40, 25);
    playlistCountLabel.setBounds(20, 250, getWidth() - 40, 25);
	
	AddMarker.setBounds(530, y, 100, 40);
	clearMarkersButton.setBounds(630, y, 100, 40);
    
	//speedSlider.setBounds(250, y, getWidth() - 270, 30);
    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);

	// Markers section - ComboBox
    markerLabel.setBounds(20, 280, 120, 20);
    markerComboBox.setBounds(145, 280, 200, 25);

	// Playlist section - ListBox
    playlistLabel.setBounds(20, 320, 100, 20);
    playlistListBox.setBounds(20, 345, getWidth() - 40, 200);
    removeTrackButton.setBounds(20, 555, 120, 30);
    clearPlaylistButton.setBounds(150, 555, 120, 30);
	positionSlider.setBounds(20, 200, getWidth() - 40, 30);
	timeLabel.setBounds(20, 230, 200, 20);
	segmentLoopButton.setBounds(250, y, 150, 40);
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
        startButton.setButtonText("||");
        startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
		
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
        prevIndex =  selectedFiles.size() - 1;
	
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
	for (auto* btn : { &loadButton, &startButton , &stopButton , &fastForwardButton , &rewindButton , &muteButton , &loopButton, &restartButton, &endButton, &addButton, &prevButton, &nextButton,&AddMarker,&clearMarkersButton, &removeTrackButton, &clearPlaylistButton,&segmentLoopButton})
	{
		btn->addListener(this);
		addAndMakeVisible(btn);
	}
	positionSlider.addMouseListener(this, true);


	// Volume slider
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.setValue(0.5);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);
	volumeSlider.setValue(1.0);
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


}
	


PlayerGUI::~PlayerGUI()
{
playlistListBox.setModel(nullptr);
}





//button clicking 
void PlayerGUI::buttonClicked(juce::Button* button)
{
    if (button ==  & loadButton)
    {
        juce::FileChooser
        chooser("Select audio files...",
			juce::File{
        },
        "*.wav;*.mp3");

        fileChooser = std::make_unique < juce::FileChooser > (
			"Select an audio file...",
			juce::File{
        },
        "*.wav;*.mp3");

        fileChooser -> launchAsync(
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
    if (button ==  & addButton)
    {
        fileChooser = std::make_unique < juce::FileChooser > (
        "Select audio files...",
        juce::File{
        },
        "*.wav;*.mp3",
        true
    );

        fileChooser -> launchAsync(
			juce::FileBrowserComponent::openMode |
			juce::FileBrowserComponent::canSelectFiles |
			juce::FileBrowserComponent::canSelectMultipleItems, [this]

        (

        const juce::FileChooser& fc)
        {
            auto files = fc.getResults();
            int previousSize = selectedFiles.size();

            for (auto & file: files)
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
    if (button ==  & prevButton)
    {
        playPreviousTrack();
    }
    if (button ==  & nextButton)
    {
        playNextTrack();
    }
    if (button ==  & startButton)
    {
        Paused = !
		Paused;

        if (Paused)
        {
            startButton.setButtonText(">");
            startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
            playerAudio.stop();

        }
        else
        {
            startButton.setButtonText("||");
            startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
            playerAudio.start();
        }
    }

    if (button ==  & stopButton)
    {
        playerAudio.stop();
        playerAudio.setPosition(0.0);
        Paused = true;
        startButton.setButtonText(">");
        startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
    }

    if (button ==  & fastForwardButton)
    {
        double position = playerAudio.getCurrentPosition();
        position += 10.0;
        playerAudio.setPosition(position);
    }
    if (button ==  & rewindButton)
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
    if (button ==  & endButton)
    {
        playerAudio.setPosition(playerAudio.getLengthInSeconds());
    }

    if (!isMuted)
    {
        savedVolume = (float) volumeSlider.getValue();
    }
    if (button ==  & muteButton)
    {

        isMuted = !isMuted;
        if (isMuted)
        {
            volumeSlider.setValue(0.0f);
        }
        if (!isMuted)
        {
            volumeSlider.setValue(savedVolume);
        }

    }
    if (button ==  & restartButton)
    {
        playerAudio.setPosition(0.0);
        playerAudio.start();
        Paused = false;
        startButton.setButtonText("||");
        startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);

    }
    if (button ==  & loopButton)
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
    if (button ==  & AddMarker)
    {
        double currentPosition = playerAudio.getCurrentPosition();
        juce::String markerName = "Marker " + juce::String(markerCounter++);
        playerAudio.addMarker(currentPosition, markerName);
        updateMarkerComboBox();
    }
    if (button ==  & clearMarkersButton)
    {
        playerAudio.clearMarkers();
        markerCounter = 1;
        updateMarkerComboBox();
    }
    if (button ==  & removeTrackButton)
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
    if (button ==  & clearPlaylistButton)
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
        startButton.setButtonText(">");
        startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
    }
}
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


	/*if (slider == &speedSlider)*/

}
void PlayerGUI::comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged)
{
    if (comboBoxThatHasChanged ==  & markerComboBox)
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
                
                    juce::MessageManager::callAsync([this](){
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

