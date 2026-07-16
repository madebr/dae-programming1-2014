cmake_minimum_required(VERSION 3.20)
project(dae)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

add_compile_definitions(-D_WIN32_WINNT=0x0601)
add_compile_definitions(-D_UNICODE -DUNICODE)

add_subdirectory(mysolutions/exercises)
add_subdirectory(mysolutions/exam)
