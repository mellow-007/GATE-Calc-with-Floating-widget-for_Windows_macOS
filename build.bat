@echo off
rem Builds bin\GATE-Calculator.exe using Zig:  pip install ziglang
cd /d "%~dp0"
python -c "import ziglang" >nul 2>nul
if errorlevel 1 goto nozig
if not exist bin mkdir bin
if exist bin\GATE-Calculator.exe del bin\GATE-Calculator.exe
if exist bin\GATE-Calculator.exe goto locked
python -m ziglang rc /fo bin\app.res src\ui\app.rc
if errorlevel 1 goto failed
python -m ziglang c++ -target x86_64-windows-gnu -std=c++17 -O2 -s -DUNICODE -D_UNICODE src\engine.cpp src\jsnum.cpp src\ui\controller.cpp src\ui\settings.cpp src\ui\main.cpp src\ui\render.cpp bin\app.res -o bin\GATE-Calculator.exe -municode -Wl,--subsystem,windows -ld2d1 -ldwrite -lwindowscodecs -lole32 -lshell32 -lgdi32 -luuid
if errorlevel 1 goto failed
python -m ziglang c++ -target x86_64-windows-gnu -std=c++17 -O2 -s -DLAYOUT_2027 -DUNICODE -D_UNICODE src\engine.cpp src\jsnum.cpp src\ui\controller.cpp src\ui\settings.cpp src\ui\main.cpp src\ui\render.cpp bin\app.res -o bin\GATE-Calculator-2027.exe -municode -Wl,--subsystem,windows -ld2d1 -ldwrite -lwindowscodecs -lole32 -lshell32 -lgdi32 -luuid
if errorlevel 1 goto failed
echo Built bin\GATE-Calculator.exe and bin\GATE-Calculator-2027.exe
exit /b 0
:nozig
echo Zig not found. Run:  pip install ziglang   then run build.bat again.
exit /b 1
:locked
echo Close the running calculator first, then run build.bat again.
exit /b 1
:failed
echo BUILD FAILED.
exit /b 1
