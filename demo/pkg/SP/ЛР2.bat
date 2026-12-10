@echo off
chcp 65001 >nul
cd /d "%~dp0"
title СП ЛР2
if not exist bin\x64\lab4.exe goto nobin

echo ===== СП ЛР2: Windows API - список користувачів (NetUserEnum) у вікні MessageBox =====
echo Код: src\lab2\lab2.cpp
bin\x64\lab2_x64.exe
echo Програма завершилась (вікно закрито).

goto end
:nobin
echo [!] Немає програм у теці bin. Запустіть Зібрати_з_коду.bat

:end
echo.
if not defined NOPAUSE pause
exit /b 0
