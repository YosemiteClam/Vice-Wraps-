@echo off
rem Builds vice_wraps.asi in this folder. Does not touch the game.
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS echo Visual Studio with C++ was not found & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
if not exist "%~dp0obj" mkdir "%~dp0obj"
cl /nologo /std:c++20 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /O2 /MT /EHsc /W4 /WX /LD /d1trimfile:"%~dp0\" vice_wraps.cpp slots.c /Foobj\ /Fe:vice_wraps.asi /link /IMPLIB:obj\vice_wraps.lib d3d11.lib dxgi.lib user32.lib ole32.lib dxguid.lib || exit /b 1
echo Built vice_wraps.asi
