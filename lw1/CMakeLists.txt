cmake_minimum_required(VERSION 3.22)
project(lw1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

set(COMMON_SOURCES Utils.cpp Utils.h Vigenere.cpp Vigenere.h Cracker.cpp Cracker.h)

add_executable(p1 p1.cpp ${COMMON_SOURCES})
add_executable(p2 p2.cpp ${COMMON_SOURCES})
add_executable(p3 p3.cpp ${COMMON_SOURCES})