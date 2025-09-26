cmake_minimum_required(VERSION 4.0)
project(wrapping_malloc C)

set(CMAKE_C_STANDARD 23)


add_library(application_lib OBJECT app/main.c app/app_lib.h app/app_lib.c)
add_executable(
        application
        $<TARGET_OBJECTS:application_lib>
)


# Create test executable
#
add_executable(
        test_program
        test/main.c
        app/app_lib.h
        app/app_lib.c
)

# Wrap malloc
#
target_link_options(
        test_program
        PUBLIC
        "-Wl,--wrap=malloc"
)


