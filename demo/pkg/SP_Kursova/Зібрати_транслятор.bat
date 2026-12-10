@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова СП: збирання a01c
setlocal
echo ===== Збирання транслятора a01c (C++17, MSVC x64) =====
call ..\_tools\vsenv.bat x64 || goto fail
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /EHsc /std:c++17 /W4 /utf-8 /O2 /Fobuild\ src\*.cpp /Fe:bin\a01c.exe || goto fail
echo Готово: bin\a01c.exe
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
