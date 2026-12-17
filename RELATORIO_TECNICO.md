# MIXAURA AUTO TUNE PRO 2.1.0 — Auditoria técnica e atualização de fontes
Data: 16/12/2026

## Resultado desta etapa
Foi inspecionado o pacote completo de fontes e executados testes DSP após as alterações indicadas abaixo. A interface gráfica não foi modificada.

## Alterações de código realizadas
1. `Source/DSP/TuneEngine.cpp`
   - O campo `midiMask`, que era recebido pelo motor mas não participava da máscara de notas, agora é aplicado quando a escala selecionada é `Custom` (scale 13) e há notas MIDI pressionadas.
   - Escalas musicais selecionadas continuam tendo precedência sobre o MIDI, preservando o comportamento coberto pelo teste existente.
   - Quando não há notas MIDI pressionadas em Custom, a máscara manual da interface continua ativa.

2. `Source/PluginProcessor.cpp`
   - Ataque do limiter passou a reduzir o ganho imediatamente por amostra; o release permanece suavizado.
   - Amostras NaN/Inf são substituídas por zero no estágio do limiter.
   - O clamp final usa o threshold configurado, em vez de permitir ±1,5.
   - Limitação: esta implementação é de segurança sample-peak. Não é limiter true-peak, não tem lookahead e não prova ausência de inter-sample peaks. O estágio modificado pertence ao processador JUCE e não pôde ser compilado neste ambiente por falta de JUCE 8.0.4 local e indisponibilidade de download.

## Testes executados nesta sessão
Compilados localmente com GCC, C++17 e `-O2`, a partir das fontes DSP:
- `OfflineTest`: PASS.
- `AudioQualityTest`: PASS.
- `PsolaStressTest`: PASS, 1000/1000 casos, zero falhas, zero amostras não finitas, zero clipping/clicks detectados.
- `RealVoiceOfflineTest`: executado com ambos os WAVs fornecidos, bloco 256; exit code 0.

## Medições nas gravações reais (44,1 kHz, estéreo)
### `voz fina.wav` (4,415 s)
- Quality: latência 1809 samples / 41,020 ms; CPU renderer offline 2,6% de um núcleo; residual mediano 16,3 cents; pico 0,2200; clipping 0; inválidas 0.
- Low Latency: 1280 samples / 29,025 ms; CPU renderer offline 1,9–2,1% de um núcleo; residual mediano 16,5 cents; pico 0,2195; clipping 0; inválidas 0.
- A correção cromática não melhora o residual nesta gravação.

### `Projeto novo - mixaura prodution.wav` (140 s)
- Quality: latência 1809 samples / 41,020 ms; CPU renderer offline 2,7% de um núcleo; residual mediano 22,3 cents; pico 0,5409; clipping 0; inválidas 0.
- Low Latency: 1280 samples / 29,025 ms; CPU renderer offline 2,1% de um núcleo; residual mediano 22,4 cents; pico 0,5409; clipping 0; inválidas 0.
- Melhora cromática pequena; não foi fornecida tonalidade de referência, portanto não se pode afirmar correção musical correta.

Os valores de CPU são do renderer offline e não equivalem a medição em FL Studio ou a garantia de ausência de underruns em tempo real.

## Pendências críticas — não declarar concluídas
1. Os dois modos ainda usam o mesmo núcleo PSOLA. Não foi criado um segundo algoritmo Heavy independente; fazer isso exige projeto DSP separado e validação auditiva/objetiva antes de substituir o motor atual.
2. Low Latency ainda mede ~29 ms a 44,1 kHz, acima da meta 0–5 ms.
3. Troca de modo durante playback não reconfigura de forma segura o motor nem atualiza PDC. O modo deve ser escolhido antes de `prepareToPlay`; não automatizar essa troca.
4. O limiter alterado não é true-peak. Ainda requer teste de oversampling/inter-sample e avaliação de distorção.
5. Não houve build do VST3 JUCE, pluginval ou teste dentro do FL Studio.
6. Não houve A/B com Waves Tune/Real-Time ou Antares instalado/licenciado. Não há medições independentes de formantes nem avaliação auditiva cega com loudness igualado.
7. Não foram comprovados testes longos de DAW, underruns, automação intensiva, nem CPU real em todos os tamanhos de buffer.

## Conclusão
Esta entrega contém correções pontuais de MIDI Custom e proteção sample-peak, além da repetição dos testes DSP e das duas medições com WAVs reais. **Não é uma versão final profissional certificada e não atende ainda à meta de latência de 5 ms nem à arquitetura de dois motores independentes.** Não foi compilado VST3 nesta sessão.
