#pragma once

#include "chowdsp_wdf/chowdsp_wdf.h"

namespace wdft = chowdsp::wdft;

class ToneStackProcessor 
{
public:

	ToneStackProcessor() = default;
	void prepare(float sampleRate);
	void reset();
	float process(float sample);

private:
    // Capacitores
    wdft::CapacitorT<float> c6{ 470e-12f }; // 470pF capacitor
    wdft::CapacitorT<float> c7{ 22e-9f };   // 22nF capacitor
    wdft::CapacitorT<float> c8{ 22e-9f };   // 22nF capacitor

    // Resistores
    wdft::ResistorT<float> r10{ 33e3 };    // 33k resistor
    wdft::ResistorT<float> r11{ 110e3 };   // 110k resistor
    wdft::ResistorT<float> r12{ 110e3 };   // 110k resistor
    wdft::ResistorT<float> r13{ 1e6 };     // 1Meg resistor
    wdft::ResistorT<float> r14{ 12.5e3 };  // 12.5k resistor
    wdft::ResistorT<float> r15{ 517e3 };   // 517k resistor 
    wdft::ResistorT<float> r16{ 10e3 };    // 10k resistor
    wdft::ResistorT<float> r17{ 10e3f };

    wdft::WDFSeriesT<float, decltype(r13), decltype(r14)> s1{ r13, r14 };

    wdft::WDFParallelT<float, decltype(s1), decltype(c8)> p1{ s1, c8 };

    wdft::WDFSeriesT<float, decltype(r12), decltype(c7)> s2{ r12, c7 };

    wdft::WDFParallelT<float, decltype(s2), decltype(p1)> p2{ s2, p1 };

    wdft::WDFSeriesT<float, decltype(r10), decltype(p2)> s3{ r10, p2 };

    wdft::WDFSeriesT<float, decltype(c6), decltype(r11)> s4{ c6, r11 };

    wdft::WDFParallelT<float, decltype(s4), decltype(s3)> p3{ s4, s3 };

    wdft::WDFSeriesT<float, decltype(p3), decltype(r15)> s5{ p3, r15 };

    wdft::WDFParallelT<float, decltype(s5), decltype(r16)> p4{ s5, r16 };

    wdft::WDFSeriesT<float, decltype(r17), decltype(p4)> s6{ r17, p4 };

    wdft::PolarityInverterT<float, decltype(s6)> i1{ s6 };
    wdft::IdealVoltageSourceT<float, decltype(s6)> vs{ s6 };
};