@echo off
cd /d "%~dp0"
py -3.12 -I start.py %*
if errorlevel 1 pause
