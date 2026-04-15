@echo off
setlocal
cd /d "%~dp0"
call "%~dp0build.bat"
if errorlevel 1 exit /b 1
echo Starting simulation...
start "" "%~dp0windmill_sim.exe"
