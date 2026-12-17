@echo off
REM Build MIXAURA AUTO TUNE HEAVY (Windows x64)
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DMIXAURA_PRODUCT=HEAVY || goto erro
cmake --build build --config Release --parallel || goto erro
ctest --test-dir build -C Release --output-on-failure || goto erro
if not exist VST3 mkdir VST3
if exist "VST3\MIXAURA AUTO TUNE HEAVY.vst3" rmdir /s /q "VST3\MIXAURA AUTO TUNE HEAVY.vst3"
xcopy /E /I /Y "build\MixAuraHeavy_artefacts\Release\VST3\MIXAURA AUTO TUNE HEAVY.vst3" "VST3\MIXAURA AUTO TUNE HEAVY.vst3\" || goto erro
echo.
echo Build MIXAURA AUTO TUNE HEAVY concluido. Para instalar, execute INSTALAR.bat como Administrador.
pause
exit /b 0
:erro
echo Falha na compilacao ou nos testes. Leia a mensagem acima.
pause
exit /b 1
