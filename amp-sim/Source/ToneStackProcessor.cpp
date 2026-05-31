#include "ToneStackProcessor.h"

void ToneStackProcessor::prepare(float sampleRate) {
    c6.prepare(sampleRate);
    c7.prepare(sampleRate);
    c8.prepare(sampleRate);
}
void ToneStackProcessor::reset() {
    c6.reset();
    c7.reset();
    c8.reset();
}
float ToneStackProcessor::process(float sample) {
    vs.setVoltage(sample);
    vs.incident(i1.reflected());
    i1.incident(vs.reflected());    
   
	return wdft::voltage<float>(r16);
}