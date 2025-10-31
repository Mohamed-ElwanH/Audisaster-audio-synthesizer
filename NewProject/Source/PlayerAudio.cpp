#include "PlayerAudio.h"
#include "PlayerGUI.h"


void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);

    if (resamplingSource != nullptr)
        resamplingSource->prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    //to not bypass the resampling source
    if (resamplingSource != nullptr)
        resamplingSource->getNextAudioBlock(bufferToFill);
    else
        bufferToFill.clearActiveBufferRegion();

	//// manually handle looping 
	//if (isLooping&& transportSource.hasStreamFinished())
	//{
	//	transportSource.setPosition(0.0);
	//	transportSource.start();
	//}
}

void PlayerAudio::releaseResources()
{
    if (resamplingSource != nullptr)
        resamplingSource->releaseResources();

    transportSource.releaseResources();
}

bool PlayerAudio::loadFile(const juce::File& file)
{
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            // Save important info BEFORE passing reader away
            auto sampleRate = reader->sampleRate;
            auto numChannels = reader->numChannels;

            // Step 1: Stop playback
            transportSource.stop();

            // Step 2: Release old resources
            if (resamplingSource != nullptr)
                resamplingSource->releaseResources();
            transportSource.releaseResources();

            // Step 3: Disconnect old sources
            transportSource.setSource(nullptr);
            resamplingSource.reset();
            readerSource.reset();

            // Step 4: Create reader source (takes ownership of reader)
            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);

            // Step 5: Connect reader to transport
            transportSource.setSource(
                readerSource.get(),
                0,
                nullptr,
                sampleRate
            );

            // Step 6: Prepare transport with the current audio settings
            transportSource.prepareToPlay(0, sampleRate);

            // Step 7: Create resampling source wrapping transport
            resamplingSource = std::make_unique<juce::ResamplingAudioSource>(
                &transportSource,
                false,
                numChannels
            );

            // Step 8: Prepare resampling source
            resamplingSource->prepareToPlay(0, sampleRate);

            return true;
        }
    }
    return false;
}
void PlayerAudio::play()
{
}

void PlayerAudio::start()
{
	transportSource.start();
}
void PlayerAudio::setGain(float gain)
{
	transportSource.setGain(gain);
}
void PlayerAudio::stop()
{
	transportSource.stop();
}

void PlayerAudio::setPosition(double pos)
{
	transportSource.setPosition(pos);
}

double PlayerAudio::getCurrentPosition() const
{
	return transportSource.getCurrentPosition();
}

double PlayerAudio::getLengthInSeconds() const
{
	return transportSource.getLengthInSeconds();
}

bool PlayerAudio::hasStreamFinished() const
{
	return !transportSource.isPlaying();
}
PlayerAudio::PlayerAudio()
{
	formatManager.registerBasicFormats();
}
void PlayerAudio::setPlaybackSpeed(double speed)
{
    if (resamplingSource != nullptr) //check if the pointer has a value 
    {
        resamplingSource->setResamplingRatio(speed); //set the resampling ratioo
    }
}

PlayerAudio::~PlayerAudio()
{

}
