#include "TriodeNNProcessor.h"
#include "tensorflow/c/c_api.h"
#include <windows.h>
#include <algorithm>
#include <JuceHeader.h>

void TriodeNNProcessor::printTensorflowDllPath()
{
    HMODULE hModule = GetModuleHandleA("tensorflow.dll");
    if (hModule != nullptr)
    {
        char path[MAX_PATH];
        GetModuleFileNameA(hModule, path, MAX_PATH);
    }
    else
    {
    }
}

void TriodeNNProcessor::prepare()
{
    printTensorflowDllPath();
    try
    {
        if (!triodeModel)
        {
            triodeModel = std::make_unique<cppflow::model>("C:/AudioPlugins/Models/triode_model");
            initializeLUT();
        }
    }
    catch (const std::exception& e)
    {
    }
}

void TriodeNNProcessor::initializeLUT()
{
    if (lutInitialized || !triodeModel) return;

    lutCache.assign(LUT_SIZE, 0.0f);
    const float VOUT_MIN = 78.7427f;
    const float VOUT_MAX = 199.9980f;

    lutStep = (lutMaxInput - lutMinInput) / static_cast<float>(LUT_SIZE - 1);
    invLutStep = 1.0f / lutStep;

    for (int i = 0; i < LUT_SIZE; ++i)
    {
        float vgk = lutMinInput + i * lutStep;

        inputData[0] = vgk / 5.0f;

        cppflow::tensor inputTensor(inputData, { 1, 1 });
        auto output = (*triodeModel)(inputTensor);
        float y_norm = output.get_data<float>()[0];

        float y_volts = ((y_norm + 1.0f) / 2.0f) * (VOUT_MAX - VOUT_MIN) + VOUT_MIN;

        lutCache[i] = y_volts;
    }

    voutAtIdle = getVoltsFromLut(0.0f); // 0.0f relativo ao bias interno

    lutInitialized = true;
}

float TriodeNNProcessor::getVoltsFromLut(float vgk_input)
{
    float vgk_total = std::clamp(vgk_input + VGK_BIAS, lutMinInput, lutMaxInput);

    float normInput = (vgk_total - lutMinInput) * invLutStep;
    int idx0 = std::clamp(static_cast<int>(normInput), 0, LUT_SIZE - 2);
    float alpha = normInput - static_cast<float>(idx0);

    return (1.0f - alpha) * lutCache[idx0] + alpha * lutCache[idx0 + 1];
}

float TriodeNNProcessor::process(float vgk)
{
    if (!lutInitialized) return 0.0f;

    float vp_volts = getVoltsFromLut(vgk);
    float ac_signal = vp_volts - voutAtIdle;
    float gain_reduction = 0.4f;

    return ac_signal * gain_reduction;
}

void TriodeNNProcessor::setIdleInput(float vgkIdle)
{
    if (!lutInitialized) return;

    float biased = std::clamp(vgkIdle + VGK_BIAS, lutMinInput, lutMaxInput);
    float normInput = (biased - lutMinInput) * invLutStep;
    int idx0 = std::clamp(static_cast<int>(normInput), 0, LUT_SIZE - 2);
    float alpha = normInput - static_cast<float>(idx0);
    voutAtIdle = (1.0f - alpha) * lutCache[idx0] + alpha * lutCache[idx0 + 1];
}