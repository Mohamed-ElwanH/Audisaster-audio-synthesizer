#pragma once							// PlayerAudio.h
#include <JuceHeader.h>

struct Marker
{
	double position;
	juce::String name;

	Marker(double pos, const juce::String& n) : position(pos), name(n) {}
};
struct AudioMetadata
{
	juce::String title;
	juce::String artist;
	juce::String genre;
	juce::String format;
	juce::String album;
	int year = 0;
	int track = 0;
	int duration = 0;
	int bitrate = 0;
	int sampleRate = 0;
	int channels = 0;
};
class PlayerAudio
{
public:
	PlayerAudio();
	~PlayerAudio();

	void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
	void releaseResources();

	bool loadFile(const juce::File& file);
	void start();
	void play();
	void stop();
	void setGain(float gain);
	void setPosition(double pos);
	double getCurrentPosition() const;
	double getLengthInSeconds() const;
	void setPlaybackSpeed(double speed);
	float getCurrentGain() const;

	//double getLength() const;
	bool hasStreamFinished() const;

	bool isPlaying() const;

	void SaveSession();
	void LoadSession();

	//Add markers functions & variables
	void addMarker(double position, const juce::String& name);
	void clearMarkers();
	std::vector<Marker>& getMarkers() { return markers; }
	const std::vector<Marker>& getMarkers() const { return markers; }
	juce::File CurrentFile;
	double LastPosition = 0.0;
	// looping and pausing states
	//bool isLooping = false;
	//bool Paused = false;
	AudioMetadata getMetadata() const { return metadata; }
	void loadMetadata(const juce::File& file);
	void setSessionFileName(const juce::String& fileName) { sessionFileName = fileName; }
	juce::String getSessionFileName() const { return sessionFileName; }

private:
	juce::AudioFormatManager formatManager;
	std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
	std::unique_ptr<juce::ResamplingAudioSource> resamplingSource;
	juce::AudioTransportSource transportSource;
	AudioMetadata metadata;
	std::vector<Marker> markers;

	juce::String sessionFileName = "LastSession.json";

	// JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};
