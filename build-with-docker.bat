@echo off
rem Your disc and title update in, the folder for the SD card out. Needs Docker Desktop, running, and about 60 GB free.
setlocal
cd /d "%~dp0"
for /f "tokens=2 delims==" %%v in ('findstr /b "VERSION=" kit.txt') do set "KITVERSION=%%v"
title FF XIII-2 recomp %KITVERSION%
echo.
echo   FF XIII-2 recomp %KITVERSION%  -  by recomp-nx, RAMIEL and wesleyxdz
echo   Bring your own game. Read INSTRUCTIONS.txt first.
echo.
docker info >nul 2>&1
if errorlevel 1 (
    echo Docker Desktop is not running. Install it from https://www.docker.com/products/docker-desktop/ , start it, and try again.
    pause
    exit /b 1
)
if not exist "for-your-sd-card" mkdir "for-your-sd-card"
echo Making the tools: long the first time, seconds after that...
docker build -t ffxiii2-switch2-kit -f switch2/docker/Dockerfile .
if errorlevel 1 goto failed
set "JOBSARG="
if defined JOBS set "JOBSARG=-e JOBS=%JOBS%"
docker run --rm %JOBSARG% -e KIT_ANY_CODE -v "%cd%\put-your-game-here:/game:ro" -v "%cd%\for-your-sd-card:/out" -v ffxiii2-switch2-work:/work ffxiii2-switch2-kit
if errorlevel 1 goto failed
explorer "%cd%\for-your-sd-card"
pause
exit /b 0
:failed
echo.
echo It did not work. The reason is in the lines above.
pause
exit /b 1
