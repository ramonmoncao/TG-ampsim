#include "PreAmpProcessor.h"

void PreAmpProcessor::prepare(float sampleRate)
{
	c1.prepare(sampleRate);
	c2.prepare(sampleRate);
	c3.prepare(sampleRate);
	c4.prepare(sampleRate);
	c5.prepare(sampleRate);
	triode1.prepare();
	triode2.prepare();
    float idle = 0.0f;
    for (int i = 0; i < 100; ++i)
        idle = triode1.process(idle);
   triode2.setIdleInput(idle);

}

void PreAmpProcessor::reset()
{
	c1.reset();
	c2.reset();
	c3.reset();
	c4.reset();
	c5.reset();
}

float PreAmpProcessor::process(float sample) {
    float gain = 0.2f;
    float whiteNoise = (((float)std::rand() / (float)RAND_MAX) * 2.0f - 1.0f) * 0.00001f;
    float inputWithNoise = (sample ) + whiteNoise;

    vs1.setVoltage(inputWithNoise);
    vs1.incident(i1.reflected());
    i1.incident(vs1.reflected());

    float v1 = wdft::voltage<float>(r7) ;

    // --- TRIODO 1 ---
    float u1Out = triode1.process(v1);

    // --- ESTÁGIO 2: Inter-estágio ---
    vs2.setVoltage(u1Out);
    vs2.incident(i2.reflected());
    i2.incident(vs2.reflected());

    float v2 = wdft::voltage<float>(r3);

    // --- TRIODO 2 ---
    float u2Out = triode2.process(v2*0.1f);

    vs3.setVoltage(u2Out);
    vs3.incident(i3.reflected());
    i3.incident(vs3.reflected());

    float finalVolts = wdft::voltage<float>(r9);
    static float x1 = 0.0f;
    static float y1 = 0.0f;
    float out = finalVolts - x1 + (0.99f * y1);
    x1 = finalVolts;
    y1 = out;

    return std::clamp(out, -1.0f, 1.0f);
}