@echo off
setlocal
where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found. Install MinGW-w64 and add its bin folder to PATH.
  pause
  exit /b 1
)
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Process\Process.cpp Scheduling\*.cpp Stack\Stack.cpp FileSystem\*.cpp Memory\*.cpp Deadlock\*.cpp DiskScheduling\*.cpp Persistence\*.cpp -o KernelCraft.exe
if errorlevel 1 (
  echo Build failed. Read the compiler errors above.
  pause
  exit /b 1
)
echo Build successful. Starting KernelCraft...
KernelCraft.exe
