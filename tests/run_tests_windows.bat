@echo off
setlocal
where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found. Install MinGW-w64 and add its bin folder to PATH.
  exit /b 1
)
g++ -I. -std=c++17 -Wall -Wextra -Wpedantic tests\PIDValidationTest.cpp Process\Process.cpp -o %TEMP%\kernelcraft_pid_test.exe || exit /b 1
%TEMP%\kernelcraft_pid_test.exe || exit /b 1
g++ -I. -std=c++17 -Wall -Wextra -Wpedantic tests\FileSystemTest.cpp FileSystem\FileSystem.cpp FileSystem\FileNode.cpp -o %TEMP%\kernelcraft_fs_test.exe || exit /b 1
%TEMP%\kernelcraft_fs_test.exe || exit /b 1
g++ -I. -std=c++17 -Wall -Wextra -Wpedantic tests\MemoryAllocationTest.cpp Memory\MemoryAllocation.cpp -o %TEMP%\kernelcraft_memory_test.exe || exit /b 1
%TEMP%\kernelcraft_memory_test.exe || exit /b 1
g++ -I. -std=c++17 -Wall -Wextra -Wpedantic tests\DiskSchedulingTest.cpp DiskScheduling\DiskScheduler.cpp -o %TEMP%\kernelcraft_disk_test.exe || exit /b 1
%TEMP%\kernelcraft_disk_test.exe || exit /b 1
g++ -I. -std=c++17 -Wall -Wextra -Wpedantic tests\PersistenceTest.cpp Persistence\SessionData.cpp Persistence\PersistenceManager.cpp Process\Process.cpp FileSystem\FileSystem.cpp FileSystem\FileNode.cpp Memory\MemoryAllocation.cpp -o %TEMP%\kernelcraft_persistence_test.exe || exit /b 1
if not exist %TEMP%\kernelcraft_persistence_storage mkdir %TEMP%\kernelcraft_persistence_storage
%TEMP%\kernelcraft_persistence_test.exe %TEMP%\kernelcraft_persistence_storage || exit /b 1
echo All standalone regression tests passed.
