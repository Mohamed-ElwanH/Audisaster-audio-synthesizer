#pragma once							// PlayerAudio.h
#include <JuceHeader.h>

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


	// looping and pausing states
    //bool isLooping = false;
    //bool Paused = false;



private:
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    std::unique_ptr<juce::ResamplingAudioSource> resamplingSource;  
    juce::AudioTransportSource transportSource;

    // JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};

