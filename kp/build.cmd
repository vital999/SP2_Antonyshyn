@echo off
rem Course project: build the A01 translator (MSVC x64) and run the tests.
setlocal
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set VSDIR=%%i
call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul || exit /b 1
if not exist bin mkdir bin
cl /nologo /EHsc /std:c++17 /W4 /utf-8 /O2 /Fobin\ src\*.cpp /Fe:bin\a01c.exe || exit /b 1
echo Translator built: bin\a01c.exe
if "%1"=="nobuildtest" exit /b 0
powershell -NoProfile -ExecutionPolicy Bypass -File run.ps1
