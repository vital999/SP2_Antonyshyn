@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова АК: множення
if not exist work mkdir work
echo ===== Курсова АК: програма множення для комп'ютера СК-16 =====
echo Множення методом зсуву і додавання; результат 32 біти: r1 - молодше слово, r2 - старше.
echo Код програми: tests\mult.as
echo.
set "A=%~1"
set "B=%~2"
if "%A%"=="" set /p A=Множене (0..32767):
if "%B%"=="" set /p B=Множник (0..32767):
if "%A%"=="" set A=32767
if "%B%"=="" set B=32767
powershell -NoProfile -Command "$t=Get-Content -Encoding UTF8 tests\mult.as; $t=$t -replace '^mcand\s+\.fill\s+-?\d+','mcand   .fill %A%' -replace '^mplier\s+\.fill\s+-?\d+','mplier  .fill %B%'; [IO.File]::WriteAllLines((Join-Path $PWD 'work\mult.as'), $t, (New-Object Text.UTF8Encoding $false))"
echo.
echo ---- Асемблювання: asm work\mult.as work\mult.mc
bin\asm.exe work\mult.as work\mult.mc || goto end
echo ---- Симуляція: sim work\mult.mc ^> work\mult.out
bin\sim.exe work\mult.mc > work\mult.out
powershell -NoProfile -File "%~dp0show.ps1" work\mult.out %A% %B%
echo.
echo Повний покроковий вивід симулятора: work\mult.out (відкрити: notepad work\mult.out)

:end
echo.
if not defined NOPAUSE pause
exit /b 0
