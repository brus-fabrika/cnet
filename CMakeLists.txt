cmake_minimum_required(VERSION 4.0)

set(CMAKE_C_COMPILER clang)

project(cnet C)

set(SOURCES
    src/main.c
    src/server.c
    src/request.c
    src/response.c
)

add_executable(cnet ${SOURCES})
target_include_directories(cnet PRIVATE src)
