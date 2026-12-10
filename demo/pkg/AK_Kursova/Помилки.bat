@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова АК: виявлення помилок асемблером
echo ===== Асемблер виявляє помилки у програмах (8 типів) =====
for %%f in (tests\errors\*.as) do (
  echo.
  echo ---- %%~nxf
  bin\asm.exe %%f work_err.mc
)
if exist work_err.mc del work_err.mc

:end
echo.
if not defined NOPAUSE pause
exit /b 0
