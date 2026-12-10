@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Перевірка встановлених програм
set OK=1
echo ===== Перевірка програм, потрібних для демонстрації =====
echo.
echo [Java 21 - для КЗП ЛР1-5]
call _tools\javachk.bat && (java -version 2>&1 | findstr /i /c:" version ") || set OK=0
echo.
echo [Python 3.11+ - для КЗП ЛР6-7]
call _tools\findpy.bat || set OK=0
if defined PY %PY% --version
echo.
echo [.NET 8 SDK - для ІПЗ]
where dotnet >nul 2>nul || goto nodotnet
dotnet --list-sdks | findstr /b "8. 9. 10." && goto dotnetok
:nodotnet
echo [!] .NET SDK 8 не знайдено - див. ПРОЧИТАЙ_СПОЧАТКУ.txt
set OK=0
:dotnetok
echo.
echo [Visual Studio C++ - для СП і курсових]
setlocal
call _tools\vsenv.bat x64 && (echo Компілятор cl знайдено & endlocal) || (endlocal & set OK=0)
cd /d "%~dp0"
echo.
if "%OK%"=="1" (echo ===== УСЕ ВСТАНОВЛЕНО. Далі запустіть 1_Підготовка.bat =====) else (echo ===== ЩОСЬ НЕ ВСТАНОВЛЕНО - див. повідомлення з [!] вище =====)

:end
echo.
if not defined NOPAUSE pause
exit /b 0
