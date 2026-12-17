@echo off
REM Instalador generico para um pacote MixAura LIVE ou HEAVY (Windows x64)
setlocal EnableExtensions
set "SRC="
for /d %%D in ("%~dp0VST3\*.vst3") do if exist "%%~fD\Contents" set "SRC=%%~fD"
set "DST=%CommonProgramFiles%\VST3"

net session >nul 2>&1
if %errorlevel% neq 0 (
  echo Clique com o botao direito em INSTALAR.bat e escolha Executar como administrador.
  pause
  exit /b 1
)
if not defined SRC (
  echo Nenhum VST3 compilado foi encontrado na pasta VST3 deste pacote.
  echo Compile primeiro usando BUILD_THIS_PRODUCT.bat.
  pause
  exit /b 1
)
if not exist "%DST%" mkdir "%DST%"
for %%F in ("%SRC%") do set "PLUGIN_NAME=%%~nxF"
if exist "%DST%\%PLUGIN_NAME%" rmdir /s /q "%DST%\%PLUGIN_NAME%"
xcopy "%SRC%" "%DST%\%PLUGIN_NAME%\" /E /I /Y >nul
if errorlevel 1 (
  echo Falha ao copiar o VST3.
  pause
  exit /b 1
)
echo.
echo Instalado: %DST%\%PLUGIN_NAME%
echo No FL Studio: Options ^> Manage plugins ^> Find plugins.
pause
