/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AmpsimAudioProcessor::AmpsimAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

AmpsimAudioProcessor::~AmpsimAudioProcessor()
{
}

//==============================================================================
const juce::String AmpsimAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AmpsimAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool AmpsimAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool AmpsimAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double AmpsimAudioProcessor::getTailLengthSeconds() const
{
    return 0.1;
}

int AmpsimAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int AmpsimAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AmpsimAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String AmpsimAudioProcessor::getProgramName (int index)
{
    return {};
}

void AmpsimAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void AmpsimAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    amplifier.prepare(getSampleRate(), samplesPerBlock);
}

void AmpsimAudioProcessor::releaseResources()
{
	amplifier.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AmpsimAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void AmpsimAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    if (buffer.getNumChannels() > 0)
    {
        auto* channelData = buffer.getWritePointer(0);
        amplifier.process(channelData, buffer.getNumSamples());

        for (int i = 1; i < buffer.getNumChannels(); ++i)
            buffer.copyFrom(i, 0, buffer.getReadPointer(0), buffer.getNumSamples());
    }
}

//==============================================================================
bool AmpsimAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* AmpsimAudioProcessor::createEditor()
{
    return new AmpsimAudioProcessorEditor (*this);
}

//==============================================================================
void AmpsimAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void AmpsimAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AmpsimAudioProcessor();
}
