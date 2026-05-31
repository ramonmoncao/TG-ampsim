#pragma once

#include "chowdsp_wdf/chowdsp_wdf.h"
#include "TriodeNNProcessor.h"

namespace wdft = chowdsp::wdft;

class PreAmpProcessor
{
public:
	PreAmpProcessor() = default;
	void prepare(float sampleRate);
	void reset();
	float process(float sample);

    TriodeNNProcessor triode1;
	TriodeNNProcessor triode2;

    wdft::ResistorT<float> r6{ 68e3f }; // 68K resistor
    wdft::ResistorT<float> r7{ 1e6f };  // 1Meg resistor
    wdft::ResistorT<float> r1{ 4.7e3f }; // Corrigido para 4.7K
    wdft::CapacitorT<float> c4{ 470e-9f }; // Corrigido para 0.47uF (470nF)
    wdft::CapacitorT<float> c1{ 1e-9f }; // 0.001uF (1nF)
    wdft::ResistorT<float> r3{ 10e3f };  // 10K resistor
    wdft::ResistorT<float> r8{ 4.7e3f }; // 4.7K resistor
    wdft::CapacitorT<float> c5{ 2.2e-6f }; // 2.2uF capacitor
    wdft::CapacitorT<float> c2{ 1e-6f }; // 1uF capacitor
    wdft::ResistorT<float> r5{ 330e3f }; // 330K resistor
    wdft::CapacitorT<float> c3{ 10e-9f }; // 0.01uF (10nF) capacitor
    wdft::ResistorT<float> r9{ 10e3f };  // 10K resistor (Carga final)

    wdft::WDFParallelT<float, decltype(r7), decltype(r6)> p1{ r7, r6 };

    wdft::PolarityInverterT<float, decltype(p1)> i1{ p1 };
    wdft::IdealVoltageSourceT<float, decltype(p1)> vs1{ p1 };

    wdft::WDFParallelT<float, decltype(r1), decltype(c4)> p2{ r1, c4 };

    wdft::WDFParallelT<float, decltype(r3), decltype(c1)> p3{ r3, c1 };

    wdft::PolarityInverterT<float, decltype(p3)> i2{ p3 };
    wdft::IdealVoltageSourceT<float, decltype(p3)> vs2{ p3 };

    wdft::WDFParallelT<float, decltype(r8), decltype(c5)> p4{ r8, c5 };

    wdft::WDFParallelT<float, decltype(r5), decltype(c3)> p5{ r5, c3 };
    wdft::WDFSeriesT<float, decltype(c2), decltype(p5)> s1{ c2, p5 };
    wdft::WDFSeriesT<float, decltype(s1), decltype(r9)> s2{ s1, r9 };

    wdft::PolarityInverterT<float, decltype(s2)> i3{ s2 };
    wdft::IdealVoltageSourceT<float, decltype(s2)> vs3{ s2 };
  
};