@echo off
chcp 65001 >nul
cd /d "%~dp0"
title СП ЛР4: лексичний аналізатор
if not exist bin\x64\lab4.exe goto nobin

echo ===== СП ЛР4: лексичний аналізатор мови A01 (скінченний автомат) =====
echo Код: src\lab4\lexer.cpp, token.h

:menu
echo.
echo  1 - tests\linear.a01        (правильна програма, лінійний алгоритм)
echo  2 - tests\branch.a01        (правильна, if/then/else)
echo  3 - tests\cycle.a01         (правильна, repeat/until)
echo  4 - tests\lexerr.a01        (лексичні помилки)
echo  5 - tests\syntax\e1_semicolon.a01 (пропущено ;)
echo  6 - tests\syntax\e3_paren.a01     (пропущено дужку)
echo  7 - tests\syntax\e9_multi.a01     (кілька помилок)
echo  8 - Мій_приклад.a01 (можна змінити в Блокноті)
echo  0 або Enter - вихід
set "N="
if not "%~1"=="" goto preset
set /p N=Оберіть файл: 
goto chosen
:preset
set "N=%~1"
set NOPAUSE=1
:chosen
set "F="
if "%N%"=="1" set "F=tests\linear.a01"
if "%N%"=="2" set "F=tests\branch.a01"
if "%N%"=="3" set "F=tests\cycle.a01"
if "%N%"=="4" set "F=tests\lexerr.a01"
if "%N%"=="5" set "F=tests\syntax\e1_semicolon.a01"
if "%N%"=="6" set "F=tests\syntax\e3_paren.a01"
if "%N%"=="7" set "F=tests\syntax\e9_multi.a01"
if "%N%"=="8" copy /y "Мій_приклад.a01" tests\my.a01 >nul & set "F=tests\my.a01"
if "%N%"=="0" goto end
if "%N%"=="" goto end
if not defined F goto menu
echo.
echo ---- Вхідна програма %F%:
type "%F%"
echo.

echo ---- Лексичний аналіз:
bin\x64\lab4.exe "%F%"
echo.
echo ---- Таблиця лексем (%F:.a01=.lex%):
type "%F:.a01=.lex%"
echo.
echo ---- Помилки (%F:.a01=.err%):
type "%F:.a01=.err%"
if defined NOPAUSE goto end
goto menu

goto end
:nobin
echo [!] Немає програм у теці bin. Запустіть Зібрати_з_коду.bat

:end
echo.
if not defined NOPAUSE pause
exit /b 0
