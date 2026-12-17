# MIXAURA LIVE / HEAVY — status técnico

## Implementado nesta revisão
- Dois alvos VST3: `MixAuraLive` e `MixAuraHeavy`.
- Identidades separadas: `com.mixaura.autotune.live` / `com.mixaura.autotune.heavy`; códigos `Lv01` / `Hv01`.
- Perfil LIVE fixa o modo Low Latency atual no `prepareToPlay`; perfil HEAVY fixa o modo Quality.
- Controle visual do perfil fica bloqueado para evitar que a pessoa converta um produto no outro. IDs e demais parâmetros existentes foram preservados.
- CMake permite compilar LIVE, HEAVY ou BOTH.

## Limitação crítica — não declarar missão concluída
Os dois alvos ainda compilam o mesmo `TuneEngine`, detector YIN e `PsolaShifter`; o que muda é o perfil de preparação do PSOLA. Isto cria dois produtos/instaláveis distintos, mas NÃO satisfaz ainda o requisito de dois algoritmos DSP independentes.

A medição anterior a 44,1 kHz encontrou aproximadamente 29,025 ms para Low Latency e 41,020 ms para Quality. A arquitetura PSOLA atual calcula a latência a partir de vários períodos da voz e não pode ser ajustada para 5–10 ms apenas alterando números sem comprometer a segurança de leitura/grãos. Portanto, não foi declarada correção de latência.

## Não realizado / não comprovado
- Não implementado um pitch shifter causal independente de baixa latência.
- Não comprovada latência de 5–10 ms, nem zero.
- Não compilado VST3 neste ambiente: JUCE 8.0.4 não está disponível localmente e a etapa FetchContent depende de rede.
- Não executado pluginval nem FL Studio.
- Não realizados renders A/B após esta revisão com as duas vozes fornecidas.
- Não medido CPU em DAW nem dropout em sessão longa.

## Próxima etapa técnica necessária
Implementar e validar um caminho LIVE causal de pitch tracking + pitch shifting com buffer/atraso explícito e limites de faixa documentados; manter o caminho Heavy de alta qualidade independente. Testar onset de notas, glissandos, vibrato, consoantes, formantes e artefatos com as gravações do usuário antes de declarar a meta atingida.
