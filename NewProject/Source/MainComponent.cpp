#include "MainComponent.h"


MainComponent::MainComponent()
{
	formatManager.registerBasicFormats();

	// Add buttons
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

	setSize(500, 250);
	setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
	shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
	transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
	transportSource.getNextAudioBlock(bufferToFill);

	// manually handle looping 
	if (isLooping && transportSource.hasStreamFinished())
	{
		transportSource.setPosition(0.0);
		transportSource.start();
	}
}

void MainComponent::releaseResources()
{
	transportSource.releaseResources();
}

void MainComponent::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colours::transparentBlack);
}
//button intailizations 
void MainComponent::resized()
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
    
    
    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);
}
    bool isMuted = false;
float volume;
//button clicking logic
void MainComponent::buttonClicked(juce::Button* button)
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
					if (auto* reader = formatManager.createReaderFor(file))
					{
						// 🔑 Disconnect old source first
						transportSource.stop();
						transportSource.setSource(nullptr);
						readerSource.reset();

						// Create new reader source
						readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);

						// Attach safely
						transportSource.setSource(readerSource.get(),
							0,
							nullptr,
							reader->sampleRate);
						transportSource.start();
						Paused = false;
                    startButton.setButtonText("||");
						startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
                }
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
            transportSource.stop();

        }
        else
        {
            startButton.setButtonText("||");
            startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
            transportSource.start();
        }
    }

	if (button == &stopButton)
	{
		transportSource.stop();
		transportSource.setPosition(0.0);
        Paused = true;
        startButton.setButtonText(">");
        startButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
    }

	if (button == &fastForwardButton)
	{
		double position = transportSource.getCurrentPosition();
		position += 10.0;
		transportSource.setPosition(position);
	}
	if (button == &rewindButton)
	{
		double position = transportSource.getCurrentPosition();
		position += -10.0;

		if (position <= 0.0)
		{
			position = 0.0;
			transportSource.setPosition(position);
		}
		else
		{
			transportSource.setPosition(position);
		}
	}
    if (button == &endButton)
    {
        transportSource.setPosition(transportSource.getLengthInSeconds());
    }

	if (!isMuted)
	{
		volume = (float)volumeSlider.getValue();
	}
	if (button == &muteButton)
	{
		
		isMuted = !isMuted;
		if (isMuted)
		{
			volumeSlider.setValue(0.0f);
		}
		if(!isMuted)
		{
			volumeSlider.setValue(volume);
		}

	}
	if(button == &restartButton)
    {
        transportSource.setPosition(0.0);
        transportSource.start();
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

void MainComponent::sliderValueChanged(juce::Slider* slider)
{
	if (slider == &volumeSlider)
		transportSource.setGain((float)slider->getValue());

}

