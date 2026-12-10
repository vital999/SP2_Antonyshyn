@echo off
chcp 65001 >nul
cd /d "%~dp0"
title СП ЛР3
if not exist bin\x64\lab4.exe goto nobin

echo ===== СП ЛР3: бібліотека DLL (підрахунок слів), неявне і явне зв'язування =====
echo Код: src\lab3\wordcount.cpp (DLL), implicit.cpp, explicit.cpp
echo.
echo ---- Неявне зв'язування (через wordcount.lib). Вводьте рядки, порожній рядок - кінець:
bin\x64\implicit.exe
echo.
echo ---- Явне зв'язування (LoadLibrary / GetProcAddress). Вводьте рядки, порожній рядок - кінець:
bin\x64\explicit.exe
echo.
echo ---- Експорт DLL (dumpbin /exports):
type bin\x64\wordcount_exports.txt

goto end
:nobin
echo [!] Немає програм у теці bin. Запустіть Зібрати_з_коду.bat

:end
echo.
if not defined NOPAUSE pause
exit /b 0
