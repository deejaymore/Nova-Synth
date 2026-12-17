@echo off
rem Compila Nova Synth (Windows, Visual Studio 2022 o posterior con "Desarrollo para escritorio con C++").
setlocal
cd /d "%~dp0"
rem Ajustes locales opcionales (no se suben a git), por ejemplo cargar vcvars64.bat a mano
if exist "%~dp0build.local.bat" call "%~dp0build.local.bat"
if defined VSINSTALLDIR goto build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (echo No se encuentra Visual Studio. & exit /b 1)
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (echo Falta el componente C++ de Visual Studio. & exit /b 1)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
:build
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build || exit /b 1
echo.
echo VST3 listo en:     %~dp0build\NovaSynth_artefacts\Release\VST3\Nova Synth.vst3
echo Programa listo en: %~dp0build\NovaSynth_artefacts\Release\Standalone\Nova Synth.exe
