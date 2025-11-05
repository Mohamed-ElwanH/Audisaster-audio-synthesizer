#pragma once							// PlayerAudio.h
#include <JuceHeader.h>

struct Marker
{
	double position;
	juce::String name;

	Marker(double pos, const juce::String& n) : position(pos), name(n) {}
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

	//double getLength() const;
	bool hasStreamFinished() const;
	void setPlaybackSpeed(double speed);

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

private:
	juce::AudioFormatManager formatManager;
	std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
	juce::AudioTransportSource transportSource;
	std::unique_ptr<juce::ResamplingAudioSource> resamplingSource;
	double currentSampleRate = 44100.0;
	int lastBlockSize = 512;
	std::vector<Marker> markers;

	// JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};
