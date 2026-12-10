@echo off
chcp 65001 >nul
cd /d "%~dp0"
title СП: збирання ЛР1-5
echo ===== Збирання ЛР1-ЛР5 компілятором Microsoft C/C++ і асемблером MASM =====
cd /d "%~dp0src"
call build.cmd x86 || goto fail
cd /d "%~dp0src"
call build.cmd x64 || goto fail
cd /d "%~dp0"
for %%a in (x86 x64) do (
  if not exist bin\%%a mkdir bin\%%a
  copy /y src\out\%%a\*.exe bin\%%a\ >nul
  copy /y src\out\%%a\*.dll bin\%%a\ >nul
  copy /y src\out\%%a\*.txt bin\%%a\ >nul
)
echo Готово: програми скопійовано в bin\x86 і bin\x64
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
