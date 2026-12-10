@echo off
rem Налаштовує середовище компілятора Microsoft C/C++ (cl, link, ml).
rem Виклик: call vsenv.bat x64   або   call vsenv.bat x86
set "VSARCH=%~1"
if "%VSARCH%"=="" set "VSARCH=x64"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto novs
set "VSDIR="
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR goto novs
if not exist "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" goto novs
set "VSCMD_START_DIR=%CD%"
call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" %VSARCH% >nul
where cl >nul 2>nul || goto novs
exit /b 0
:novs
echo [!] Компілятор Visual Studio C++ не знайдено - див. ПРОЧИТАЙ_СПОЧАТКУ.txt, крок 1.
exit /b 1
