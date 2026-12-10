@echo off
rem Знаходить Python 3.11+ і записує команду запуску в змінну PY.
set "PY="
py -3 -c "import sys; sys.exit(0 if sys.version_info>=(3,11) else 1)" >nul 2>nul && set "PY=py -3"
if defined PY exit /b 0
python -c "import sys; sys.exit(0 if sys.version_info>=(3,11) else 1)" >nul 2>nul && set "PY=python"
if defined PY exit /b 0
echo [!] Python 3.11 або новіший не знайдено. Див. ПРОЧИТАЙ_СПОЧАТКУ.txt
exit /b 1
