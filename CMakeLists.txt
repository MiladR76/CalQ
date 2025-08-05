cmake_minimum_required(VERSION 3.10)
project(ActiveGuardExample)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable all warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Create executable
add_executable(active_guard_example example_usage.cpp)

# Set compiler flags for better debugging
set_target_properties(active_guard_example PROPERTIES
    COMPILE_FLAGS "-g -O0"
)