@echo off
setlocal
cd /d "%~dp0"
if not exist "frontend\index.html" (
  echo ERROR: frontend\index.html was not found.
  pause
  exit /b 1
)
echo Opening the KernelCraft browser dashboard...
start "" "%~dp0frontend\index.html"
echo.
echo The frontend runs locally in your browser and does not require Python or a server.
echo Keep this window open if you want to read this message; you may close it now.
