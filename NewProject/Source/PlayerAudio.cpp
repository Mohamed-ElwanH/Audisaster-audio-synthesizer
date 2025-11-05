#include "PlayerAudio.h"
#include "PlayerGUI.h"
#include <fileref.h>
#include <tag.h>

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    lastBlockSize = samplesPerBlockExpected;
    currentSampleRate = sampleRate;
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
	SaveSession();
	transportSource.releaseResources();
    if (resamplingSource != nullptr)
        resamplingSource->releaseResources();

}
bool PlayerAudio::loadFile(const juce::File& file)
{
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            // Stop playback first
            transportSource.stop();
            
            // CHANGE THIS - Release old resources in proper order
            if (resamplingSource != nullptr)
            {
                resamplingSource->releaseResources();
                resamplingSource.reset();
            }
            
            transportSource.setSource(nullptr);
            transportSource.releaseResources();
            
            // Reset reader source
            readerSource.reset();
            
            // Create new reader source
            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
            
            // Connect reader to transport source
            transportSource.setSource(
                readerSource.get(),
                0,
                nullptr,
                reader->sampleRate
            );
            
            // ADD THIS LINE - Prepare transport source first
            transportSource.prepareToPlay(lastBlockSize, currentSampleRate);
            
            // Create resampling source
            resamplingSource = std::make_unique<juce::ResamplingAudioSource>(
                &transportSource,
                false,  // don't delete input
                reader->numChannels
            );
            
            // ADD THIS LINE - Prepare the resampling source immediately
            resamplingSource->prepareToPlay(lastBlockSize, currentSampleRate);
            
            CurrentFile = file;
            
            // Start playback
            transportSource.start();
            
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
    return transportSource.hasStreamFinished(); 
}

bool PlayerAudio::isPlaying() const  
{
    return transportSource.isPlaying();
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
	SaveSession();
}

//Last session Functions
void PlayerAudio::SaveSession()
{
	juce::DynamicObject::Ptr session = new juce::DynamicObject();
	LastPosition = getCurrentPosition();
	session->setProperty("LastFile", CurrentFile.getFullPathName());
	session->setProperty("LastPosition", LastPosition);

	juce::var json(session.get());
	juce::String jsonString = juce::JSON::toString(json);

    juce::File appDataDir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
    juce::File appFolder = appDataDir.getChildFile("AudioPlayer");
    
    // Create directory if it doesn't exist
    if (!appFolder.exists())
        appFolder.createDirectory();
    
    juce::File saveFile = appFolder.getChildFile("LastSession.json");
    saveFile.replaceWithText(jsonString);
    
    DBG("Session saved to: " + saveFile.getFullPathName());
}
void PlayerAudio::LoadSession()
{
    juce::File appDataDir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
    juce::File appFolder = appDataDir.getChildFile("AudioPlayer");
    juce::File loadFile = appFolder.getChildFile("LastSession.json");
	if (loadFile.existsAsFile())
	{
		juce::var json = juce::JSON::parse(loadFile);

		if (json.isObject())
		{
			juce::String lastFilePath = json["LastFile"].toString();
			double lastPosition = (double)json["LastPosition"];

			if (lastFilePath.isNotEmpty())
			{
				juce::File file(lastFilePath);
				if (file.existsAsFile())
				{
					this->loadFile(file);
					transportSource.setPosition(lastPosition);
                }
			}
		}
	}
}

//Add markers functions
void PlayerAudio::addMarker(double position, const juce::String& name)
{
	markers.push_back(Marker(position, name));

	std::sort(markers.begin(), markers.end(),[](const Marker& a, const Marker& b) { return a.position < b.position; });
}

void PlayerAudio::clearMarkers()
{
	markers.clear();
}