#include "PlayerAudio.h"
#include "PlayerGUI.h"
#include <fileref.h>
#include <tag.h>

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
	SaveSession();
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
            loadMetadata(file); 
            transportSource.start();
            return true;
            
        }
    }
    return false;
}
void PlayerAudio::loadMetadata(const juce::File& file)
{
    metadata = AudioMetadata(); 
    TagLib::FileRef tagFile(file.getFullPathName().toStdString().c_str());
    if (!tagFile.isNull() && tagFile.tag())
    {       
            TagLib::Tag* tag = tagFile.tag();
            metadata.title = juce::String::fromUTF8(tag->title().toCString(true));
            metadata.artist = juce::String::fromUTF8(tag->artist().toCString(true));
            metadata.album = juce::String::fromUTF8(tag->album().toCString(true));
            metadata.genre = juce::String::fromUTF8(tag->genre().toCString(true));
            metadata.year = tag->year();
            metadata.track = tag->track();
            
            // Use filename as title if tag is empty
            if (metadata.title.isEmpty())
                metadata.title = file.getFileNameWithoutExtension();
            
            if (metadata.artist.isEmpty())
                metadata.artist = "Unknown Artist";
            if (tagFile.audioProperties())
        {
            TagLib::AudioProperties* prop = tagFile.audioProperties();
            
            metadata.duration = prop->lengthInSeconds();
            metadata.bitrate = prop->bitrate();
            metadata.sampleRate = prop->sampleRate();
            metadata.channels = prop->channels();
        }
        
        // Determine format from file extension
        juce::String extension = file.getFileExtension().toLowerCase();
        if (extension == ".mp3")
            metadata.format = "MP3";
        else if (extension == ".wav")
            metadata.format = "WAV";
        else if (extension == ".flac")
            metadata.format = "FLAC";
        else if (extension == ".ogg")
            metadata.format = "OGG";
        else
            metadata.format = extension.substring(1).toUpperCase();
    }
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
float PlayerAudio::getCurrentGain() const
{
	return transportSource.getGain();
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

	if (!appFolder.exists())
		appFolder.createDirectory();

	juce::File saveFile = appFolder.getChildFile(sessionFileName);
	saveFile.replaceWithText(jsonString);

	DBG("Session saved to: " + saveFile.getFullPathName());
}
void PlayerAudio::LoadSession()
{
	juce::File appDataDir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
	juce::File appFolder = appDataDir.getChildFile("AudioPlayer");
	juce::File loadFile = appFolder.getChildFile(sessionFileName);  // CHANGED: Use member variable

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