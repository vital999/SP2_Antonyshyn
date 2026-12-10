@echo off
chcp 65001 >nul
cd /d "%~dp0"
title СП ЛР1 x86
if not exist bin\x64\lab4.exe goto nobin

echo ===== СП ЛР1 (x86): змішане програмування C++ і асемблера =====
echo X = A2 + C1 - D2/2 + K. Обчислення в C++ і в асемблерній процедурі calc, результати порівнюються.
echo Код: src\lab1\main.cpp, src\lab1\x86\calc.asm
echo Введіть три цілі числа (наприклад 1200, -45, 3001), кожне - Enter.
echo.
bin\x86\lab1_x86.exe

goto end
:nobin
echo [!] Немає програм у теці bin. Запустіть Зібрати_з_коду.bat

:end
echo.
if not defined NOPAUSE pause
exit /b 0
