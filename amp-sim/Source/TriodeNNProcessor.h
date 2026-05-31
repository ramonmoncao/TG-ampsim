#pragma once
#include "cppflow/cppflow.h"
#include <vector>
#include <memory>

class TriodeNNProcessor
{
public:
    TriodeNNProcessor() = default;
    void prepare();
    float process(float vgk);
    void printTensorflowDllPath();
    void setIdleInput(float vgkIdle);
    float getVoltsFromLut(float vgk_input);

    // Getters necessários para o Debug e Processamento Externo
    float getBias() const { return VGK_BIAS; }
    float getIdleV() const { return voutAtIdle; }

private:
    std::unique_ptr<cppflow::model> triodeModel;
    std::vector<float> inputData{ 0.0f };

    static constexpr int LUT_SIZE = 4096;
    std::vector<float> lutCache;

    // Deixe esses limites conforme o seu dataset do Python
    float lutMinInput = -3.0f;
    float lutMaxInput = 0.3f; // Ajustado conforme seu checkLimits.py
    float lutStep = 0.0f;
    float invLutStep = 0.0f;
    bool  lutInitialized = false;

    // Constantes de Bias
    static constexpr float VGK_BIAS = -0.8f;
    float voutAtIdle = 0.0f;

    // Limites de Desnormalização (Valores exatos do Python)
    static constexpr float V_OUT_MIN = 78.7427f;
    static constexpr float V_OUT_MAX = 199.9980f;

    void initializeLUT();
};