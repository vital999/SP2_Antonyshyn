@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова АК: збирання
setlocal
echo ===== Збирання асемблера і симулятора СК-16 (C99, MSVC) =====
call ..\_tools\vsenv.bat x64 || goto fail
cd /d "%~dp0"
if not exist build mkdir build
if not exist bin mkdir bin
cl /nologo /O2 /W3 /utf-8 /D_CRT_SECURE_NO_WARNINGS /Fobuild\ src\asm.c /Fe:bin\asm.exe || goto fail
cl /nologo /O2 /W3 /utf-8 /D_CRT_SECURE_NO_WARNINGS /Fobuild\ src\sim.c /Fe:bin\sim.exe || goto fail
echo Готово: bin\asm.exe, bin\sim.exe
goto end
:fail
cd /d "%~dp0"
echo [!] Збирання не вдалося
if not defined NOPAUSE pause
exit /b 1

:end
echo.
if not defined NOPAUSE pause
exit /b 0
