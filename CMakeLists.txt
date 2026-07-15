cmake_minimum_required(VERSION 4.2)
project(particlefiresimulation)
set(CMAKE_PREFIX_PATH "E:/msys64/mingw64/lib/cmake/SDL3")
find_package(SDL3 CONFIG REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXE_LINKER_FLAGS "-static -mwindows")

add_executable(particlefiresimulation main.cpp
        Screen.cpp
        Screen.h
        Particle.cpp
        Particle.h
        Swarm.cpp
        Swarm.h)

target_link_libraries(particlefiresimulation
        PRIVATE
            SDL3::SDL3
)