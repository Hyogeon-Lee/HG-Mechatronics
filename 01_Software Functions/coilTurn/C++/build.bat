@echo off
rem Build coilTurn.dll (MSVC x64). Needs the C++ tools of Visual Studio or Build Tools.
setlocal
cd /d "%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo MSVC C++ tools not found.
    exit /b 1
)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 || exit /b 1
cl /nologo /O2 /W4 /EHsc /utf-8 /LD /DCOILTURN_BUILD coilTurn.cpp /Fe:coilTurn.dll || exit /b 1
del coilTurn.obj coilTurn.exp coilTurn.lib 2>nul
