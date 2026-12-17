# MIXAURA AUTO TUNE LIVE + HEAVY

Dois produtos VST3 Windows x64, C++17/JUCE 8: MIXAURA AUTO TUNE LIVE e MIXAURA AUTO TUNE HEAVY. Ambos preservam a interface e os IDs de parâmetros atuais.

## Controls
- **Corrigir Voz**: detecta a frequência fundamental, escolhe a nota permitida mais próxima da escala e aplica a correção ao áudio via PSOLA. O botão liga/desliga o processamento real.
- **Retune Speed**: controla a velocidade de aproximação à nota-alvo.
- **Note Transition**: suaviza a troca do deslocamento de correção entre notas consecutivas.
- **Humanize**: aumenta gradualmente o tempo de correção em notas sustentadas para preservar expressão.
- **Flex-Tune**: cria uma zona de tolerância em torno da nota; pequenas inflexões passam, mas desvios grandes e notas fora da escala continuam sendo corrigidos.
- **Correction Amount**: intensidade contínua da correção, de 0% (sem alteração de pitch) a 100% (correção completa).
- **Input / Output**: ganho de entrada e saída aplicado ao caminho seco e corrigido.
- **Mix**: mistura suavizada entre o áudio original e o áudio corrigido.
- **Magic**: torna Retune/Transition mais rápidos e reduz Humanize.
- **Limiter + Threshold**: redução imediata de ganho em picos (sample-peak), release suavizado e sanitização de amostras não finitas. Não é limiter true-peak/lookahead.
- **Formant**: ajuste independente de -6 a +6 semitons.
- **Perfil LIVE**: fixa a configuração Low Latency atual do PSOLA. A auditoria anterior mediu cerca de 29,025 ms a 44,1 kHz na configuração testada; ainda NÃO atinge 5–10 ms e não deve ser anunciado como latência quase zero.
- **Perfil HEAVY**: fixa a configuração de qualidade do PSOLA, com latência anteriormente medida em cerca de 41,020 ms a 44,1 kHz.
- **A4 Reference** (420–460 Hz): referência de afinação (432 / 440 / 442 Hz).
- **Vocal Range, Root Note e Scale**: seletores compactos; a seleção de escala inclui 14 escalas e Custom.
- **Allowed notes keyboard**: clique nas teclas para incluir/bloquear notas (muda para Custom).
- **Bypass**: comparação A/B alinhada pela latência, também exposta ao host.
- Medidores IN/OUT, nota detectada, nota-alvo, cents e frequência.

## DSP
`Source/PitchDetection` (YIN) → `Source/PitchCorrection` (quantizador de escala, corretor, TD-PSOLA com sincronização de fase e overlap-add normalizado) → `Source/DSP/TuneEngine`.
Os dois produtos têm identidades VST3 distintas e perfil fixo de preparação. IMPORTANTE: nesta etapa, ambos ainda usam o mesmo núcleo YIN + TuneEngine + TD-PSOLA; portanto, a separação de pacotes/identidade está implementada, mas ainda não existe um algoritmo Live independente do Heavy. O preset MixAura Auto Tune 100% usa hard-lock de pitch (sem follower lento, Humanize, Flex-Tune ou preservação de vibrato), com PSOLA e formantes preservados. O valor exato por sample rate está em `RELATORIO_FINAL.md`.

## Build (Windows 10/11)
Requires Visual Studio 2022 (Desktop C++), CMake ≥ 3.22, Git.
```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DMIXAURA_PRODUCT=BOTH
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```
Outputs: `build/MixAuraLive_artefacts/Release/VST3/MIXAURA AUTO TUNE LIVE.vst3` e `build/MixAuraHeavy_artefacts/Release/VST3/MIXAURA AUTO TUNE HEAVY.vst3`. Para compilar apenas um pacote, use `-DMIXAURA_PRODUCT=LIVE` ou `HEAVY`. This project builds the VST3 effect only; the Windows workflow runs CTest and pluginval, then uploads an install ZIP as a temporary Actions artifact; it does not publish a GitHub Release.

## Install in FL Studio
Copy the `.vst3` to `C:\Program Files\Common Files\VST3\`, then Options → Manage plugins → Find plugins. Insert on the vocal track's mixer slot.

## GitHub Actions
Push this folder as a repo root; `.github/workflows/build-windows.yml` builds, tests and uploads the VST3 artifact.

## Real recording diagnostics
`AutoTune007RealVoiceTest <16-bit PCM WAV> [block-size ...]` measures both DSP modes without altering the input file. It reports latency, pitch residual, RMS, peaks, sample-step percentiles, clipping/non-finite counts and real-time CPU ratio. This offline diagnostic is not a substitute for auditioning a render in FL Studio.

## Estado da separação LIVE / HEAVY
Os alvos CMake, códigos VST3, bundle IDs e perfis fixos são independentes. A arquitetura DSP ainda compartilha YIN/PSOLA; a meta LIVE de 5–10 ms continua pendente e não está validada no FL Studio. Não anunciar como latência zero/quase zero até existir motor causal dedicado, medição de PDC e teste auditivo/DAW.

## Updating
Edit sources, update the version in `project()` in CMakeLists.txt, rebuild, run tests, replace the `.vst3` (FL Studio closed).

## Versao 2.0 - Atualizacao profissional
- Correcao natural: sem cortes entre silabas (correcao mantida em pausas curtas, retorno suave), filtro mediano contra erros de oitava, detector YIN com fallback para voz soprosa e gate em -60 dB.
- Presets de fábrica: AUTOTUNE PESADO, AUTOTUNE EXTREMO, AUTOTUNE NATURAL, TRAP MELODIC, VOZ GRAVE, VOZ AGUDA, FUNK VOCAL, RAP VOCAL, MODO RÁPIDO, CORREÇÃO SUAVE e MixAura Auto Tune 100%. Para uso ao vivo, AUTOTUNE NATURAL combinado com Low Latency; para hard-lock robótico de estúdio, MixAura Auto Tune 100%.
- Controles: Key, Scale, Auto Key, Speed, Note Transition, Correction Amount, Humanize, Formant, Vibrato, Flex-Tune, Range, Reference Tuning, Input, Output, Mix, Bypass, Monitor (Corrigido / Original / Delta) e Scale Notes.
- 12 tonalidades (C, C#, D, Eb, E, F, F#, G, Ab, A, Bb, B) e 15 escalas: Chromatic, Major, Minor, Harmonic/Melodic Minor, Dorian, Phrygian, Lydian, Mixolydian, Locrian, pentatonicas, Blues, Whole Tone e Custom.
- Auto Key com indice de confianca, tom alternativo e aviso de sinal com acompanhamento/acordes.
- Nova interface: medidor de afinacao, grafico de pitch original x corrigido, teclado de notas, medidores IN/OUT.

## Acesso de desenvolvimento
Esta configuração do plugin não inclui cliente de licença, tela de ativação nem validação por senha/chave. O VST3 de desenvolvimento abre diretamente para testes na DAW. O sistema de licenças do painel de vendas é separado e não bloqueia este build.


## MixAura Auto-Tune Pro — refinamento 2.1.0

- Mantém o ID interno do plugin para preservar compatibilidade de sessões e atualização do VST3 existente.
- Corrige o piso de Speed/Note Transition no motor: valores sub-0,5 ms do preset `MixAura Auto Tune 100%` agora chegam ao corretor sem serem elevados silenciosamente a 1 ms.
- A preservação de formantes continua ativa no modo padrão do PSOLA; o controle Formant aplica deslocamento deliberado independente.
- O modo Low Latency continua baseado no PSOLA atual. Sua latência declarada permanece dependente da faixa vocal e não deve ser confundida com zero-latência.

Esta atualização é código-fonte e validação DSP. Não declara equivalência sonora com Antares/Waves nem substitui teste do VST3 no FL Studio.
