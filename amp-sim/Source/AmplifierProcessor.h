#pragma once
#include "ToneStackProcessor.h"
#include "PreAmpProcessor.h"
#include "juce_dsp/juce_dsp.h"

class AmplifierProcessor
{
public:
	AmplifierProcessor() = default;
	void prepare(double sampleRate, int maximumSamplePerBlock);
	void reset();
	void process(float* inputs, int numSamples);
	PreAmpProcessor preAmp;
	ToneStackProcessor toneStack;
private:
	juce::dsp::Oversampling<float> oversampler{ 8 };
};