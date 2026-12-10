@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова АК: тестові програми
if not exist work mkdir work
echo ===== Курсова АК: 20 тестових програм для нових команд =====
dir /b tests\t*.as
:menu
echo.
set "N="
if not "%~1"=="" goto preset
set /p N=Номер тесту (1..20; 0 або Enter - вихід): 
goto chosen
:preset
set "N=%~1"
set NOPAUSE=1
:chosen
if "%N%"=="0" goto end
if "%N%"=="" goto end
set "T="
if %N% LSS 10 (for %%f in (tests\t0%N%_*.as) do set "T=%%~nf") else (for %%f in (tests\t%N%_*.as) do set "T=%%~nf")
if not defined T goto menu
echo.
echo ---- Програма tests\%T%.as:
type tests\%T%.as
echo.
echo ---- asm + sim:
bin\asm.exe tests\%T%.as work\%T%.mc || goto again
bin\sim.exe work\%T%.mc > work\%T%.out
powershell -NoProfile -File "%~dp0show.ps1" work\%T%.out
:again
if defined NOPAUSE goto end
goto menu

:end
echo.
if not defined NOPAUSE pause
exit /b 0
