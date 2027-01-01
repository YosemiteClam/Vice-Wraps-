@echo off
rem Tries the plugin without the game running. Build the plugin first.
rem Usage: test.cmd "C:\path\to\Grand Theft Auto VI\game"   (its files are only read)
setlocal
cd /d "%~dp0"
if "%~1"=="" echo Say where the game folder is & exit /b 1
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS echo Visual Studio with C++ was not found & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
if not exist "%~dp0obj" mkdir "%~dp0obj"
cl /nologo /std:c++20 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /O2 /MT /EHsc /W3 test_coat.cpp /Foobj\ /Fe:obj\test_coat.exe /link user32.lib || exit /b 1
obj\test_coat.exe || exit /b 1
cl /nologo /std:c++20 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /O2 /MT /EHsc /W3 pretend.cpp ..\plugin\slots.c /Foobj\ /Fe:obj\pretend.exe /link d3d12.lib d3d11.lib dxguid.lib dxgi.lib user32.lib ole32.lib || exit /b 1
obj\pretend.exe "%~dp0obj\pretend" "%~1" "%~dp0..\plugin\vice_wraps.asi"
