@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Курсова СП: транслятор A01
set "CC=cl"
call ..\_tools\vsenv.bat x64 >nul || set "CC=none"
cd /d "%~dp0"
if not exist work mkdir work
echo ===== Курсовий проєкт СП: транслятор мови A01 у C (a01c) =====
echo Етапи: лексичний, синтаксичний, семантичний аналіз, генерація C, компіляція cl, компонування link.
if "%CC%"=="none" echo [!] Visual Studio не знайдено: C-код буде згенеровано, а exe візьмемо готовий з теки prebuilt.
:menu
echo.
echo  1 - linear.a01   (лінійний алгоритм)
echo  2 - branch.a01   (розгалуження if/then/else)
echo  3 - cycle.a01    (цикл repeat/until)
echo  4 - lexical.a01  (лексичні помилки)
echo  5 - syntax.a01   (синтаксичні помилки)
echo  6 - semantic.a01 (семантичні помилки)
echo  7 - Мій_приклад.a01 (можна змінити в Блокноті)
echo  0 або Enter - вихід
set "N="
if not "%~1"=="" goto preset
set /p N=Ваш вибір: 
goto chosen
:preset
set "N=%~1"
set NOPAUSE=1
:chosen
set "B="
if "%N%"=="1" copy /y tests\linear.a01 work\linear.a01 >nul & set "B=linear"
if "%N%"=="2" copy /y tests\branch.a01 work\branch.a01 >nul & set "B=branch"
if "%N%"=="3" copy /y tests\cycle.a01 work\cycle.a01 >nul & set "B=cycle"
if "%N%"=="4" copy /y tests\errors\lexical.a01 work\lexical.a01 >nul & set "B=lexical"
if "%N%"=="5" copy /y tests\errors\syntax.a01 work\syntax.a01 >nul & set "B=syntax"
if "%N%"=="6" copy /y tests\errors\semantic.a01 work\semantic.a01 >nul & set "B=semantic"
if "%N%"=="7" copy /y "Мій_приклад.a01" work\my.a01 >nul & set "B=my"
if "%N%"=="0" goto end
if "%N%"=="" goto end
if not defined B goto menu
for %%e in (lex err ast c obj exe cc.log) do if exist work\%B%.%%e del work\%B%.%%e
echo.
echo ---- Вхідна програма:
type work\%B%.a01
echo.
echo.
echo ---- Трансляція: a01c work\%B%.a01 --cc %CC%
bin\a01c.exe work\%B%.a01 --cc %CC%
if errorlevel 1 goto errors
if "%CC%"=="none" if exist prebuilt\%B%.exe copy /y prebuilt\%B%.exe work\%B%.exe >nul
echo.
echo ---- Згенерований код на C (work\%B%.c):
type work\%B%.c
if not exist work\%B%.exe goto again
echo.
echo ---- Запуск work\%B%.exe (вводьте числа, кожне - Enter):
work\%B%.exe
echo.
echo [код завершення %errorlevel%]
goto again
:errors
echo.
echo ---- Файл помилок work\%B%.err:
type work\%B%.err
:again
if defined NOPAUSE goto end
echo.
pause
goto menu

:end
echo.
if not defined NOPAUSE pause
exit /b 0
