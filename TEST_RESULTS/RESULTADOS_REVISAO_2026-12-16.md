# Resultados de validação — revisão de separação LIVE / HEAVY
Data: 16/12/2026

## Testes DSP compilados localmente com GCC 14 / C++17
- OfflineTest: 39 verificações PASS; inclui 44,1 / 48 / 88,2 / 96 kHz, escalas, hard tune, formantes, Auto-Key e latência.
- AudioQualityTest: 68 verificações PASS; inclui continuidade, vibrato, tolerância, respiração, Auto-Key e teste de CPU sintético.
- PsolaStressTest: 1000/1000; failures=0, non-finite=0, clipped=0, click=0, level=0.

## Gravações fornecidas pelo usuário
### voz fina.wav — 44,1 kHz, estéreo, 4,415 s
- Quality: 1809 samples / 41,020 ms; CPU offline 2,6% de um núcleo; pitch residual mediano 16,0 c entrada / 16,3 c saída; pico 0,2269 entrada / 0,2200 saída; clipping 0%; invalid 0.
- LowLatency: 1280 samples / 29,025 ms; CPU offline 1,9% de um núcleo; pitch residual mediano 16,0 c entrada / 16,5 c saída; pico 0,2269 entrada / 0,2195 saída; clipping 0%; invalid 0.
- Esta escala/medição cromática não demonstra correção para uma tonalidade específica. A alteração foi pequena e não indica melhoria para este trecho.

### Projeto novo - mixaura prodution.wav — 44,1 kHz, estéreo, 140,000 s
- Quality: 1809 samples / 41,020 ms; CPU offline 2,7% de um núcleo; pitch residual mediano 24,4 c entrada / 22,3 c saída; pico 0,5409 entrada / 0,5409 saída; clipping 0%; invalid 0.
- LowLatency: 1280 samples / 29,025 ms; CPU offline 2,1% de um núcleo; pitch residual mediano 24,4 c entrada / 22,4 c saída; pico 0,5409 entrada / 0,5409 saída; clipping 0%; invalid 0.
- A melhora medida é pequena; não comprova afinação correta em uma escala musical específica.

## Interpretação e limites
- Os testes acima validam os módulos DSP atuais, não os dois produtos VST3 dentro de uma DAW.
- A CPU é medida no renderer offline e não representa benchmark em tempo real do FL Studio.
- Sample peak/clipping foi medido; true peak/inter-sample peak não foi medido nesta rodada.
- A latência atual não atingiu a meta de 5–10 ms. Não declarar o produto LIVE como latência zero ou quase zero.
- Os dois alvos VST3 foram separados no CMake e têm identidades distintas, mas continuam compartilhando YIN + TuneEngine + PSOLA. A separação de algoritmos independentes e a validação no FL Studio permanecem pendentes.
- Não houve compilação VST3 real nesta máquina: JUCE 8.0.4 não está instalada; a dependência CMake usa FetchContent e a rede necessária não está disponível. A validação de sintaxe do CMake com uma camada JUCE simulada não equivale à compilação JUCE.
