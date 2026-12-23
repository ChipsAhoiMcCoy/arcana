@echo off
rem Play P3R with the dev server enabled for inspection and hot reload.
cd /d "%~dp0.."
echo Starting Persona 3 Reload...
python tools\p3.py play %*
if errorlevel 1 pause
