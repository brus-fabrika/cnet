cmake_minimum_required(VERSION 4.0)

project(cnet C)

set(CMAKE_C_COMPILER clang)


set(SOURCES
    src/main.c
    src/server.c
    src/request.c
    src/response.c
    src/map/ssnode.c
    src/map/ssmap.c
)

add_executable(cnet ${SOURCES})

set_property(TARGET cnet PROPERTY C_STANDARD 23)

target_include_directories(cnet PRIVATE src)

#target_compile_options(cnet PRIVATE -Wall -Werror -Wextra -Wpedantic)
