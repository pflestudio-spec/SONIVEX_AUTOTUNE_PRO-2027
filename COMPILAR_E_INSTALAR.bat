@echo off
REM Compila LIVE + HEAVY, executa os testes DSP e instala os dois VST3.
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DMIXAURA_PRODUCT=BOTH || goto erro
cmake --build build --config Release --parallel || goto erro
ctest --test-dir build -C Release --output-on-failure || goto erro
for /r build %%d in (*.vst3) do if exist "%%d\Contents" (
  echo Copiando "%%d" para %CommonProgramFiles%\VST3
  if exist "%CommonProgramFiles%\VST3\%%~nxd" rmdir /s /q "%CommonProgramFiles%\VST3\%%~nxd"
  xcopy /E /I /Y "%%d" "%CommonProgramFiles%\VST3\%%~nxd\" || goto erro
)
echo.
echo LIVE e HEAVY compilados, testados e copiados. Confira os avisos acima.
pause
exit /b 0
:erro
echo Falha. Verifique Visual Studio 2022, CMake, Git e a saida acima.
pause
exit /b 1
