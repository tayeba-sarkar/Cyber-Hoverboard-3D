@echo off
cd /d "%~dp0"
set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
set "FG=%USERPROFILE%\Downloads\freeglut-mingw-master\freeglut-mingw-master"
g++ main.cpp -std=c++11 -I"%FG%\include" "%FG%\lib\x64\libfreeglut.a" -lopengl32 -lglu32 -lwinmm -lgdi32 -o CyberHoverboardModern.exe
if errorlevel 1 goto failed
copy /y "%FG%\bin\x64\freeglut.dll" .
if errorlevel 1 goto failed
CyberHoverboardModern.exe
pause
exit /b
:failed
echo Build or DLL copy failed.
pause
