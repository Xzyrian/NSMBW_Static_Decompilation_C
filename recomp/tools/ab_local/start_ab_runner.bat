@echo off
rem Run the agents' A/B tests on this PC (tools\ab_local\README.md). Leave this window open;
rem close it or press Ctrl+C to stop. Extra options go to ab_runner.py (e.g. --parallel 6).
cd /d "%~dp0"
set PY=
where py >nul 2>nul && set "PY=py -3"
if not defined PY where python >nul 2>nul && set "PY=python"
if not defined PY (
  echo Python 3.8 or newer is needed: https://www.python.org/downloads/
  pause
  exit /b 1
)
title nsmbw A/B runner
%PY% ab_runner.py serve %*
pause
