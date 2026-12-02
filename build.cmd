@echo off
rem Build all labs for one platform: build.cmd x86 | build.cmd x64
setlocal
set ARCH=%1
if "%ARCH%"=="" set ARCH=x64
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set VSDIR=%%i
call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" %ARCH% >nul || exit /b 1
set OUT=out\%ARCH%
if not exist %OUT% mkdir %OUT%
set CFLAGS=/nologo /EHsc /Od /Zi /utf-8 /W3 /Fo%OUT%\ /Fd%OUT%\

echo === Lab 1 (%ARCH%)
if "%ARCH%"=="x86" (
  ml /nologo /c /coff /Zi /Fo%OUT%\calc.obj lab1\x86\calc.asm || exit /b 1
) else (
  ml64 /nologo /c /Zi /Fo%OUT%\calc.obj lab1\x64\calc.asm || exit /b 1
)
cl %CFLAGS% lab1\main.cpp %OUT%\calc.obj legacy_stdio_definitions.lib /Fe%OUT%\lab1_%ARCH%.exe || exit /b 1

echo === Lab 2 (%ARCH%)
cl %CFLAGS% /DUNICODE /D_UNICODE /FAcs /Fa%OUT%\lab2.cod lab2\lab2.cpp /Fe%OUT%\lab2_%ARCH%.exe || exit /b 1

echo === Lab 3 (%ARCH%)
cl %CFLAGS% /LD lab3\wordcount.cpp /Fe%OUT%\wordcount.dll /link /IMPLIB:%OUT%\wordcount.lib || exit /b 1
cl %CFLAGS% lab3\implicit.cpp %OUT%\wordcount.lib /Fe%OUT%\implicit.exe || exit /b 1
cl %CFLAGS% lab3\explicit.cpp /Fe%OUT%\explicit.exe || exit /b 1

dumpbin /nologo /exports %OUT%\wordcount.dll > %OUT%\wordcount_exports.txt
dumpbin /nologo /dependents %OUT%\implicit.exe %OUT%\explicit.exe > %OUT%\dependents.txt
echo === Lab 4-5 (%ARCH%)
cl %CFLAGS% lab4\lexer.cpp lab4\main.cpp /Fe%OUT%\lab4.exe || exit /b 1
cl %CFLAGS% /Ilab4 lab4\lexer.cpp lab5\parser.cpp lab5\main.cpp /Fe%OUT%\lab5.exe || exit /b 1

echo Build %ARCH% OK
