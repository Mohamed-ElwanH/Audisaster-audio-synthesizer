
#include "PlayerGUI.h"
#include "PlayerAudio.h"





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
	AddMarker.setBounds(240, y, 100, 40);
	clearMarkersButton.setBounds(350, y, 100, 40);
    
	//speedSlider.setBounds(250, y, getWidth() - 270, 30);
    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);

	//the list box for markers
	markerLabel.setBounds(20, 160, 100, 20);
	markerListBox.setBounds(20, 185, getWidth() - 40, 150);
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
}

void PlayerGUI::releaseResources()
{
	playerAudio.releaseResources();
}


void PlayerGUI::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colours::transparentBlack);
}


PlayerGUI::PlayerGUI()
{
	for (auto* btn : { &loadButton, &startButton , &stopButton , &fastForwardButton , &rewindButton , &muteButton , &loopButton, &restartButton, &endButton ,&AddMarker,&clearMarkersButton})
	{
		btn->addListener(this);
		addAndMakeVisible(btn);
	}

	// Volume slider
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.setValue(0.5);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);

	markerListBox.setModel(this);
	markerListBox.setColour(juce::ListBox::backgroundColourId, juce::Colours::darkgrey);
	addAndMakeVisible(markerListBox);
	addAndMakeVisible(markerLabel);

	//Speed slider
	/*speedSlider.setRange(0.5, 2.0);
	speedSlider.setCentrePosition(5, 5);*/
	volumeSlider.setValue(1.0);
	//speedSlider.addListener(this);
	//addAndMakeVisible(speedSlider);
}

PlayerGUI::~PlayerGUI()
{
}





//button clicking 
void PlayerGUI::buttonClicked(juce::Button* button)
{
	if (button == &loadButton)
	{
		juce::FileChooser chooser("Select audio files...",
			juce::File{},
			"*.wav;*.mp3");

		fileChooser = std::make_unique<juce::FileChooser>(
			"Select an audio file...",
			juce::File{},
			"*.wav;*.mp3");

		fileChooser->launchAsync(
			juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
			[this](const juce::FileChooser& fc)
			{
				auto file = fc.getResult();
				if (file.existsAsFile())
				{
					playerAudio.loadFile(file);
					playerAudio.clearMarkers();  // Clear markers when loading new file
					markerCounter = 1;
					markerListBox.updateContent();
				}
			});

	}

	if (button == &startButton)
	{
		Paused = !Paused;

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

	if (button == &stopButton)
	{
		playerAudio.stop();
		playerAudio.setPosition(0.0);
		Paused = true;
		startButton.setButtonText(">");
		startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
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

	if (!isMuted)
	{
		savedVolume = (float)volumeSlider.getValue();
	}
	if (button == &muteButton)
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
	if (button == &restartButton)
	{
		playerAudio.setPosition(0.0);
		playerAudio.start();
		Paused = false;
		startButton.setButtonText("||");
		startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);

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
			loopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::grey);
		}
	}
	if (button == &AddMarker)
	{
		double currentPosition = playerAudio.getCurrentPosition();
		juce::String markerName = "Marker " + juce::String(markerCounter++);
		playerAudio.addMarker(currentPosition, markerName);
		markerListBox.updateContent();
	}
	if (button == &clearMarkersButton)
	{
		playerAudio.clearMarkers();
		markerCounter = 1;
		markerListBox.updateContent();
	}
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
	if (slider == &volumeSlider)
		playerAudio.setGain((float)slider->getValue());


	/*if (slider == &speedSlider)*/

}
int PlayerGUI::getNumRows()
{
	return playerAudio.getMarkers().size();
}
void PlayerGUI::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
	if (rowIsSelected)
		g.fillAll(juce::Colours::lightblue);
	else
		g.fillAll(juce::Colours::white);

	g.setColour(juce::Colours::black);

	const auto& markers = playerAudio.getMarkers();
	if (rowNumber < markers.size())
	{
		const auto& marker = markers[rowNumber];
		juce::String text = marker.name + " - " + formatTime(marker.position);
		g.drawText(text, 5, 0, width - 10, height, juce::Justification::centredLeft, true);
	}
}

void PlayerGUI::listBoxItemClicked(int row, const juce::MouseEvent& e)
{
	const auto& markers = playerAudio.getMarkers();
	if (row < markers.size())
	{
		playerAudio.setPosition(markers[row].position);

		// Start playing when clicking a marker
		if (Paused)
		{
			playerAudio.start();
			Paused = false;
			startButton.setButtonText("||");
			startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
		}
	}
}
juce::String PlayerGUI::formatTime(double seconds)
{
	int mins = (int)seconds / 60;
	int secs = (int)seconds % 60;
	return juce::String::formatted("%d:%02d", mins, secs);
}