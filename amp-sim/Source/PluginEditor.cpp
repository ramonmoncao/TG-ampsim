/*******************************************************************************
    This file contains the basic framework code for a JUCE plugin editor.

*******************************************************************************/
#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AmpsimAudioProcessorEditor::AmpsimAudioProcessorEditor (AmpsimAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (1095, 450);

    // Example: Load an image from BinaryData (replace with your image if needed)
    backgroundImage = juce::ImageCache::getFromMemory(BinaryData::background_png, BinaryData::background_pngSize);
}

AmpsimAudioProcessorEditor::~AmpsimAudioProcessorEditor()
{
}

//==============================================================================
void AmpsimAudioProcessorEditor::paint (juce::Graphics& g)
{
    if (!backgroundImage.isNull())
    {
        g.drawImage(backgroundImage, getLocalBounds().toFloat(),
                    juce::RectanglePlacement::stretchToFit);
    }
    else
    {
        g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    }
}

void AmpsimAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}
