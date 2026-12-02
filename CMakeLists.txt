cmake_minimum_required(VERSION 3.16)
project(KernelCraft LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(KernelCraft
    main.cpp
    Process/Process.cpp
    Scheduling/FCFS.cpp
    Scheduling/SJF.cpp
    Scheduling/PriorityScheduler.cpp
    Scheduling/RoundRobin.cpp
    Scheduling/Queue.cpp
    Scheduling/CircularQueue.cpp
    Scheduling/PriorityQueue.cpp
    Scheduling/SchedulingComparison.cpp
    Stack/Stack.cpp
    FileSystem/FileNode.cpp
    FileSystem/FileSystem.cpp
    Memory/FIFO.cpp
    Memory/LRU.cpp
    Memory/Optimal.cpp
    Memory/MemoryAllocation.cpp
    Memory/PageReplacementComparison.cpp
    Deadlock/Graph.cpp
    Deadlock/DeadlockDetector.cpp
    DiskScheduling/DiskScheduler.cpp
    DiskScheduling/DiskComparison.cpp
    Persistence/SessionData.cpp
    Persistence/PersistenceManager.cpp
)

if(MSVC)
    target_compile_options(KernelCraft PRIVATE /W4)
else()
    target_compile_options(KernelCraft PRIVATE -Wall -Wextra -Wpedantic)
endif()
