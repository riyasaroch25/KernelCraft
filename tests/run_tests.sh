#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
CXX=${CXX:-g++}
FLAGS=(-std=c++17 -Wall -Wextra -Wpedantic)
"$CXX" -I. "${FLAGS[@]}" tests/PIDValidationTest.cpp Process/Process.cpp -o /tmp/kernelcraft_pid_test
/tmp/kernelcraft_pid_test
"$CXX" -I. "${FLAGS[@]}" tests/FileSystemTest.cpp FileSystem/FileSystem.cpp FileSystem/FileNode.cpp -o /tmp/kernelcraft_fs_test
/tmp/kernelcraft_fs_test
"$CXX" -I. "${FLAGS[@]}" tests/MemoryAllocationTest.cpp Memory/MemoryAllocation.cpp -o /tmp/kernelcraft_memory_test
/tmp/kernelcraft_memory_test >/tmp/kernelcraft_memory_test.log
"$CXX" -I. "${FLAGS[@]}" tests/DiskSchedulingTest.cpp DiskScheduling/DiskScheduler.cpp -o /tmp/kernelcraft_disk_test
/tmp/kernelcraft_disk_test
"$CXX" -I. "${FLAGS[@]}" tests/PersistenceTest.cpp Persistence/*.cpp Process/Process.cpp FileSystem/FileSystem.cpp FileSystem/FileNode.cpp Memory/MemoryAllocation.cpp -o /tmp/kernelcraft_persistence_test
mkdir -p /tmp/kernelcraft_persistence_storage
/tmp/kernelcraft_persistence_test /tmp/kernelcraft_persistence_storage
printf '\nAll standalone regression tests passed.\n'
