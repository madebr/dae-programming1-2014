cmake_minimum_required(VERSION 4.2)
project(dae)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>" CACHE PATH "Runtime output directory")

add_definitions(-DNOMINMAX)
add_definitions(-D_WIN32_WINNT=0x0601)
add_definitions(-D_UNICODE -DUNICODE)

add_subdirectory(mysolutions/exercises)
add_subdirectory(mysolutions/exam)
