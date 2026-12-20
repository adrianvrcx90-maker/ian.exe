@echo off
setlocal
cd /d "%~dp0"
title VillagePilot Pro - Build Windows

echo ========================================
echo       VILLAGEPILOT PRO - BUILD
echo ========================================
echo.

where cmake >nul 2>&1
if errorlevel 1 ( echo ERROR: CMake no disponible. & goto error )
where windeployqt >nul 2>&1
if errorlevel 1 ( echo ERROR: Qt 6 no esta en PATH. & goto error )

cmake -S . -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto error
cmake --build build --config Release --parallel
if errorlevel 1 goto error

if not exist Portable mkdir Portable
copy /Y "build\Release\VillagePilotPro.exe" "Portable\"
if errorlevel 1 goto error
windeployqt --release --compiler-runtime "Portable\VillagePilotPro.exe"
if errorlevel 1 goto error

echo.
echo COMPILACION FINALIZADA - Portable\VillagePilotPro.exe
start "" "Portable"
pause
exit /b 0

:error
echo ERROR DURANTE LA COMPILACION. Revisa los mensajes.
pause
exit /b 1