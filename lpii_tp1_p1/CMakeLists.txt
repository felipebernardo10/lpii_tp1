cmake_minimum_required(VERSION 3.16)
project(lpii_tp1_p1 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(meu_exe
    src/main.c
    src/matrix.c
)

target_compile_options(meu_exe PRIVATE -O2 -Wall -Wextra -Wpedantic)
target_link_libraries(meu_exe PRIVATE Threads::Threads)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(meu_exe PRIVATE -g)
endif()
