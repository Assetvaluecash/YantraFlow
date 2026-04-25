cmake_minimum_required(VERSION 3.10)
project(YantraFlow CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Edge chip optimization
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -flto")
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g -Wall -Wextra")

include_directories(include)

# Standard Autopilot Binary
add_executable(YantraFlow
    src/main.cpp
    src/control_loop.cpp
)

# SITL Simulator Binary (Physics Engine)
add_executable(yantraflow_sitl
    src/sitl_simulator.cpp
    src/control_loop.cpp
)

# Platform-specific linking
if(UNIX)
    target_link_libraries(YantraFlow pthread rt)
    target_link_libraries(yantraflow_sitl pthread rt)
endif()
if(WIN32)
    target_link_libraries(YantraFlow ws2_32)
    target_link_libraries(yantraflow_sitl ws2_32)
endif()
