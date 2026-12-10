cmake_minimum_required(VERSION 4.4)
project(municipal-fiber-mst C)
set(CMAKE_C_STANDARD 11)

add_executable(municipal-fiber-mst src-files/main.c
        header-files/graph.h
        src-files/graph.c
        src-files/mst.c
        src-files/ui.c
        src-files/scenarios.c
        header-files/mst.h
        header-files/scenarios.h
        header-files/ui.h)

target_include_directories(municipal-fiber-mst PRIVATE header-files)