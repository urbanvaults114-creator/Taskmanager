
@echo off
cd /d "C:\Users\Usman Ali\OneDrive\Desktop\TaskManager"

set PATH=C:\msys64\ucrt64\bin;%PATH%

echo Compiling Task Manager...
g++ -std=c++17 -Ibackend/include backend/src/TaskList.cpp backend/src/main.cpp -o server.exe -lws2_32 -lwsock32

if errorlevel 1 (
    echo.
    echo COMPILATION FAILED!
    pause
    exit /b
)

echo.
echo Starting Task Manager...
server.exe

echo.
echo Server stopped or failed!
pause
