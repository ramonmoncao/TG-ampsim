#include "AmplifierProcessor.h"
#include "AmplifierDebugTest.h"

void AmplifierProcessor::prepare(double sampleRate, int maximumSamplePerBlock) {
	float factor = (float)oversampler.getOversamplingFactor();
	double oversampledRate = sampleRate * factor;
	oversampler.initProcessing(maximumSamplePerBlock);
	preAmp.prepare((float)oversampledRate);
	toneStack.prepare((float)oversampledRate);

	reset();

	float silence = 0.0f;
	int warmupSamples = (int)(oversampledRate * 0.1f); // 100ms na taxa oversampled
	for (int i = 0; i < warmupSamples; ++i)
	{
		silence = preAmp.process(0.0f);
		toneStack.process(silence);
	}

}
void AmplifierProcessor::reset() {
	oversampler.reset();
	preAmp.reset();
	toneStack.reset();
}
void AmplifierProcessor::process(float* channelData, int numSamples) {

	juce::ScopedNoDenormals noDenormals;

	float* channels[] = { channelData };
	juce::dsp::AudioBlock<float> block(channels, 1, (size_t)numSamples);

	auto oversampledBlock = oversampler.processSamplesUp(block);
	const int numOversampledSamples = (int)oversampledBlock.getNumSamples();

	float* oversampledData = oversampledBlock.getChannelPointer(0);

	for (int i = 0; i < numOversampledSamples; ++i)
	{
		float sample = oversampledData[i];

		float preAmpOut = preAmp.process(sample);
		float out = toneStack.process(preAmpOut);

		oversampledData[i] = out;
	}

	oversampler.processSamplesDown(block);
}