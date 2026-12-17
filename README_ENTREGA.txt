MIXAURA AUTO TUNE HEAVY — PACOTE DE CODIGO-FONTE
Windows 10/11 x64

Este e um pacote independente de codigo-fonte para o produto HEAVY.
A interface existente e os IDs dos parametros foram preservados.

COMPILACAO:
1. Instale Visual Studio 2022 com Desktop development with C++, CMake 3.22+ e Git.
2. Execute BUILD_THIS_PRODUCT.bat. A primeira configuracao baixa JUCE 8.0.4 e exige acesso a internet.
3. O script compila o VST3, executa os testes DSP e copia o VST3 para VST3\.
4. Execute INSTALAR.bat como Administrador para instalar no Windows.
5. No FL Studio, use Options > Manage plugins > Find plugins.

LIMITES IMPORTANTES:
- Este ZIP contem codigo-fonte, nao um VST3 precompilado.
- O perfil LIVE ainda mede aproximadamente 29,025 ms na configuracao de teste a 44,1 kHz; a meta de 5-10 ms NAO foi atingida.
- O perfil HEAVY mede aproximadamente 41,020 ms a 44,1 kHz na configuracao de teste.
- Nesta revisao os dois produtos ainda compartilham o nucleo YIN + TuneEngine + PSOLA; a independencia algoritmica total ainda nao foi implementada.
- Nao houve compilacao JUCE/VST3 nem validacao em FL Studio nesta sessao.

Consulte README.md e RELATORIO_SEPARACAO_LIVE_HEAVY.md para os detalhes.
