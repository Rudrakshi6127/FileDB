
cmake_minimum_required(VERSION 3.12)

project(FileDB LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable thread support
find_package(Threads REQUIRED)

# Core database library
add_library(filedb_core
    src/database.cpp
    src/file_manager.cpp
    src/index_manager.cpp
)

target_include_directories(filedb_core PUBLIC include)

target_link_libraries(filedb_core PUBLIC Threads::Threads)

# Main application
add_executable(filedb src/main.cpp)
target_link_libraries(filedb PRIVATE filedb_core)

# Unit tests
add_executable(unit_tests tests/test_database.cpp)
target_link_libraries(unit_tests PRIVATE filedb_core)

# Usage demonstration
add_executable(usage_example examples/usage_example.cpp)
target_link_libraries(usage_example PRIVATE filedb_core)

# Enable testing
enable_testing()

add_test(
    NAME DatabaseTests
    COMMAND unit_tests
)
