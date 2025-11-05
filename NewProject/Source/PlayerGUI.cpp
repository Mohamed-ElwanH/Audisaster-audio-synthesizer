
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
    
	//speedSlider.setBounds(250, y, getWidth() - 270, 30);
    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);

	speedSlider.setBounds(70, 160, getWidth() - 90, 30);//Makes it stretch with the window width

	//the area for the waveform
	waveformBounds = juce::Rectangle<int>(20, 200, getWidth() - 40, 80); //get width so width would equal window width - 40 px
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

	//so the wave form would be drawn
	DrawWaveform(g);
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
	speedSlider.setRange(0.5, 2.0);
	speedSlider.setCentrePosition(5, 5);
	speedSlider.setValue(1.0);
	speedSlider.addListener(this);
	addAndMakeVisible(speedSlider);


	//label to show the speed 
	speedLabel.setText("Speed", juce::dontSendNotification);
	speedLabel.attachToComponent(&speedSlider, true);
	addAndMakeVisible(speedLabel);

	startTimer(30); //update every 30 ms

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

					LoadWaveform(file); //for the waveform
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

//to update the wav eform every frame
void PlayerGUI::timerCallback()
{
	repaint(); //to update every 30ms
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
		float linePosX = waveformBounds.getX() +(float)(currentPos / length) * width;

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

PlayerGUI::~PlayerGUI()
{
}
