@echo off
rem Get the latest code, build the game (nsmbw.exe) into ..\game, and start it.
rem Double-click this file, or run it from a command prompt (extra options go to build.py:
rem --clean, --jobs N; see build.py).
rem  0. Needs your New Super Mario Bros. Wii disc image (USA, rev 2: .iso, .rvz, .wbfs ...) in the
rem     INSERT_ROM_HERE folder at the top of the repository; the first build extracts it with
rem     DolphinTool, which comes with Dolphin (tools\prepare_game_code.py).
rem  1. Updates the code from GitHub (git pull, fast-forward only: local changes are never
rem     overwritten - if it can't update, it says so and builds what is here).
rem  2. Builds.
rem  3. Offers to start the game (starts it by itself after 10 seconds). Started by the game's
rem     Update (the title list, when GitHub has a newer commit: runtime\rt_selfupdate.c), it
rem     starts the game straight away.

rem cmd reads a .bat while running it, so one that git pull rewrites mid-run goes wrong:
rem run a copy from %TEMP% instead, in this folder.
if defined NSMBW_BUILD_DIR goto copied
set "NSMBW_BUILD_DIR=%~dp0"
copy /y "%~f0" "%TEMP%\nsmbw_build_windows.bat" >nul || goto copied
call "%TEMP%\nsmbw_build_windows.bat" %*
exit /b %errorlevel%
:copied
cd /d "%NSMBW_BUILD_DIR%"

set PY=
where py >nul 2>nul && set "PY=py -3"
if not defined PY where python >nul 2>nul && set "PY=python"
if not defined PY goto nopython
%PY% -c "import sys; sys.exit(sys.version_info < (3, 8))" >nul 2>nul || goto nopython

where git >nul 2>nul
if errorlevel 1 (
  echo == git not found: building the code that is here, without updating ==
  goto deps
)
echo == updating the code ^(git pull --ff-only^) ==
git pull --ff-only
if errorlevel 1 (
  echo.
  echo Could not update ^(local changes, another branch, or offline^) - building the code that is here.
  echo.
  if defined NSMBW_AFTER_UPDATE goto fail
)

:deps
if not exist "..\INSERT_ROM_HERE" mkdir "..\INSERT_ROM_HERE"
%PY% -c "import ziglang" >nul 2>nul
if errorlevel 1 (
  echo Installing zig ^(the C compiler, as a Python package^)...
  %PY% -m pip install --user ziglang
  if errorlevel 1 goto fail
)
%PY% -c "import PIL" >nul 2>nul || %PY% -m pip install --user pillow

echo == building ==
%PY% build.py %*
if errorlevel 1 goto fail

echo.
if defined NSMBW_AFTER_UPDATE goto start
choice /c YN /t 10 /d Y /m "Start the game now"
if errorlevel 2 goto end
:start
if not exist ..\game\nsmbw.exe (
  echo ..\game\nsmbw.exe not found
  goto fail
)
pushd ..\game
start "" nsmbw.exe
popd
exit /b 0

:nopython
echo Python 3.8 or newer is needed: https://www.python.org/downloads/
echo ^(in the installer, tick "Add python.exe to PATH"^), then run this again.
goto end
:fail
echo.
echo FAILED - see above
if defined NSMBW_AFTER_UPDATE echo ^(the update didn't build: the game in ..\game is still the one you had^)
:end
echo.
pause
