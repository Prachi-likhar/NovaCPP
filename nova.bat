@echo off
setlocal

if "%~1"=="clean" goto cmd_clean
if "%~1"=="agent" goto cmd_agent
if "%~1"=="dev" goto cmd_dev
if "%~1"=="watch" goto cmd_dev
if "%~1"=="build" goto cmd_build
if "%~1"=="run" goto cmd_run
if "%~1"=="test" goto cmd_test

echo Usage: nova [run^|build^|test^|clean^|dev^|agent]
exit /b 0

:cmd_clean
echo [NovaCPP] Cleaning build artifacts...
if exist build rmdir /s /q build
echo [NovaCPP] Done.
exit /b 0

:cmd_agent
node scripts\agent-cli.js %2 %3 %4 %5 %6 %7 %8 %9
exit /b %errorlevel%

:cmd_dev
call :prepare
if errorlevel 1 exit /b 1
node scripts\dev-watcher.js
exit /b %errorlevel%

:cmd_build
call :prepare
if errorlevel 1 exit /b 1
cmake --build build --parallel
if errorlevel 1 exit /b 1
if "%~2"=="run" cmake --build build --target run-html
call :run_binary
exit /b %errorlevel%

:cmd_run
call :prepare
if errorlevel 1 exit /b 1
cmake --build build --parallel
if errorlevel 1 exit /b 1
cmake --build build --target run-html
call :run_binary
exit /b %errorlevel%

:cmd_test
call :prepare
if errorlevel 1 exit /b 1
cmake --build build --parallel
if errorlevel 1 exit /b 1
if exist scripts\run-all-tests.py goto run_py_tests
ctest --test-dir build --output-on-failure
exit /b %errorlevel%

:run_py_tests
python scripts\run-all-tests.py
exit /b %errorlevel%

:prepare
call :ensure_mingw_path
if not exist build\CMakeCache.txt call :configure_cmake
if errorlevel 1 exit /b 1
if exist scripts\bundle-vendor.js node scripts\bundle-vendor.js
if errorlevel 1 exit /b 1
exit /b 0

:ensure_mingw_path
where cl.exe >nul 2>nul
if not errorlevel 1 exit /b 0
where g++.exe >nul 2>nul
if not errorlevel 1 exit /b 0
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
exit /b 0

:configure_cmake
where cl.exe >nul 2>nul
if not errorlevel 1 goto configure_default
where g++.exe >nul 2>nul
if errorlevel 1 goto configure_default
where mingw32-make.exe >nul 2>nul
if errorlevel 1 goto configure_default
cmake -B build -G "MinGW Makefiles"
exit /b %errorlevel%

:configure_default
cmake -B build
exit /b %errorlevel%

:run_binary
if exist build\Debug\NovaCPP.exe goto run_debug
if exist build\Release\NovaCPP.exe goto run_release
if exist build\NovaCPP.exe goto run_single
echo [NovaCPP Error] Executable not found in build\Debug\, build\Release\, or build\
exit /b 1

:run_debug
build\Debug\NovaCPP.exe
exit /b %errorlevel%

:run_release
build\Release\NovaCPP.exe
exit /b %errorlevel%

:run_single
build\NovaCPP.exe
exit /b %errorlevel%
