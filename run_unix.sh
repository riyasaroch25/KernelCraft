#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Process/Process.cpp Scheduling/*.cpp Stack/Stack.cpp FileSystem/*.cpp Memory/*.cpp Deadlock/*.cpp DiskScheduling/*.cpp Persistence/*.cpp -o KernelCraft
exec ./KernelCraft
