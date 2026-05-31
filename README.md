# Amp-Sim: Simulador de Amplificador com Machine Learning

Este projeto é um simulador de amplificador de áudio desenvolvido em C++ utilizando JUCE para o processamento de áudio e integração com plugins VST3 e cppflow para inferência de modelos de Machine Learning (TensorFlow) em tempo real. O objetivo é simular o comportamento de amplificadores reais utilizando modelos treinados em TensorFlow e exportados para uso no plugin.

---

## Especificação do Projeto

- **Processamento de Áudio:** Utiliza a estrutura do JUCE para criar um plugin de áudio (VST3).
- **Inferência de Machine Learning:** Integração com cppflow para rodar modelos TensorFlow (.pb) exportados.
- **Modelos:** Os modelos devem ser previamente treinados e exportados em formato `.pb` (protobuf).

---

## Estrutura do Projeto

- `Source/` — Código fonte principal do plugin
- `ThirdParty/cppflow/` — Biblioteca cppflow incluída como submódulo
- `CMakeLists.txt` — Arquivo de build (caso utilize CMake)
- `README.md` — Este arquivo

---

## Requisitos

### Bibliotecas Necessárias

- **JUCE Framework:** Para desenvolvimento de plugins de áudio.
- **cppflow:** Para integração com TensorFlow em C++.
- **TensorFlow C API:** cppflow depende da biblioteca compartilhada do TensorFlow (`libtensorflow.dll` no Windows).

### Dependências do Sistema

- **CMake** (recomendado para build cross-platform)
- **Compilador C++17 ou superior** (GCC, Clang, MSVC)
- **Python** (opcional, para treinar/exportar modelos TensorFlow)

---

## Passo a Passo para Compilar e Executar

### 1. Instale as Dependências

- **JUCE:** Baixe e extraia o JUCE em uma pasta de sua preferência.
- **cppflow:** Já incluso em `ThirdParty/cppflow/`.
- **TensorFlow C API:**
  - Baixe a versão correspondente ao seu sistema operacional em: https://www.tensorflow.org/install/lang_c
  - Extraia a DLL/SO/DYLIB e coloque:
    - **Windows:** `libtensorflow.dll` em `amp-sim/ThirdParty/cppflow/lib/` ou em uma pasta do PATH do sistema.

### 2. Prepare o Modelo de Machine Learning

- Treine seu modelo em Python/TensorFlow.
- Exporte o modelo em formato `.pb` (frozen graph ou SavedModel).
- Copie o arquivo `.pb` para a pasta apropriada, por exemplo:
  - `amp-sim/ThirdParty/cppflow/examples/load_frozen_graph/model.pb`
- **Importante:** O caminho do modelo deve ser ajustado no código caso você altere a localização.

### 3. Compile o Projeto

- Utilize o Projucer (JUCE) para gerar o projeto para seu IDE preferido (Visual Studio, Xcode, Code::Blocks, etc).
- Certifique-se de adicionar as seguintes configurações:
  - Inclua o diretório `ThirdParty/cppflow/include` no include path.
  - Inclua o diretório da TensorFlow C API no include path e no linker path.
  - Adicione a biblioteca do TensorFlow (`libtensorflow`) ao linker.
- Compile o projeto normalmente pelo IDE ou via CMake.

### 4. Execute/Teste o Plugin

- O plugin gerado estará disponível na pasta de build configurada pelo JUCE.
- Para testar, carregue o plugin em um host compatível (Reaper, Ableton, etc).
- Certifique-se de que o arquivo do modelo `.pb` e a DLL do TensorFlow estejam acessíveis pelo plugin.

---

## Observações Importantes
## Como gerar o arquivo `saved_model.pb` para uso no plugin

Para que o plugin funcione corretamente, você precisa gerar um modelo treinado do TensorFlow no formato `saved_model.pb`. Siga o passo a passo abaixo:

### 1. Certifique-se da versão do TensorFlow

A versão do TensorFlow instalada no Python **deve ser a mesma** da biblioteca compartilhada (`libtensorflow.dll`, `libtensorflow.so` ou `libtensorflow.dylib`) utilizada pelo plugin. Isso garante compatibilidade na hora de carregar e executar o modelo no C++.

### 2. Treine e salve o modelo

No diretório `machine-learn/`, existe um script chamado `modelTraining.py`. Este script é responsável por treinar e salvar o modelo. O trecho relevante do código é:

```python machine-learn/modelTraining.py
def serving_fn(x):
    return model(x)
