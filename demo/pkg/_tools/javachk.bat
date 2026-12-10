@echo off
rem Перевіряє, що встановлено Java 21 або новішу.
where java >nul 2>nul || goto nojava
set "JV="
set "JMAJ="
for /f "tokens=3" %%v in ('java -version 2^>^&1 ^| findstr /i /c:" version "') do set "JV=%%~v"
for /f "delims=." %%a in ("%JV%") do set "JMAJ=%%a"
if not defined JMAJ goto nojava
if %JMAJ% LSS 21 goto old
exit /b 0
:nojava
echo [!] Java не знайдено. Потрібен JDK 21 - див. ПРОЧИТАЙ_СПОЧАТКУ.txt
exit /b 1
:old
echo [!] Встановлено Java %JV%, а потрібна 21 або новіша - див. ПРОЧИТАЙ_СПОЧАТКУ.txt
exit /b 1
