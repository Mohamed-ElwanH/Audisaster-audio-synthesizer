
#include "PlayerGUI.h"
#include "PlayerAudio.h"


static juce::String formatTime(double seconds) //formats time in minutes and seconds
{
	int totalSeconds = static_cast<int>(seconds);
	int minutes = totalSeconds / 60;
	int secs = totalSeconds % 60;
	return juce::String(minutes) + ":" + juce::String(secs).paddedLeft('0', 2);
}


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
    
	//speedSlider.setBounds(250, y, getWidth() - 270, 30);
    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);
	positionSlider.setBounds(20, 200, getWidth() - 40, 30);
	timeLabel.setBounds(20, 230, 200, 20);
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
		Paused = true;
		startButton.setButtonText(">");
		startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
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
	for (auto* btn : { &loadButton, &startButton , &stopButton , &fastForwardButton , &rewindButton , &muteButton , &loopButton, &restartButton, &endButton })
	{
		btn->addListener(this);
		addAndMakeVisible(btn);
	}

	// Volume slider
	volumeSlider.setRange(0.0, 1.0, 0.01);
	volumeSlider.setValue(0.5);
	volumeSlider.addListener(this);
	addAndMakeVisible(volumeSlider);

	//Speed slider
	/*speedSlider.setRange(0.5, 2.0);
	speedSlider.setCentrePosition(5, 5);*/
	volumeSlider.setValue(1.0);
	//speedSlider.addListener(this);
	//addAndMakeVisible(speedSlider);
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
			loopButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff323e44));
		}
	}
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
	if (slider == &volumeSlider)
		playerAudio.setGain((float)slider->getValue());


	

	
	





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
}
