cmake_minimum_required(VERSION 3.21)
project(AutoTV VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt 6.8 packages
find_package(Qt6 6.8 REQUIRED COMPONENTS
    Core
    Quick
    QuickControls2
    WebSockets
    Sql
    Charts
    Concurrent
    Network
    Test
)

# PostgreSQL
find_package(PostgreSQL REQUIRED)

# Options
option(BUILD_TESTS "Build unit, integration and performance tests" ON)
option(BUILD_PLUGINS "Build protocol plugins" ON)
option(ENABLE_SANITIZERS "Enable address/undefined sanitizers" OFF)

if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

# Global compile options for automotive-grade code
add_compile_options(
    -Wall -Wextra -Wpedantic -Werror
    -Wno-unused-parameter
    -fstack-protector-strong
)

# Source directories
add_subdirectory(src)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_PLUGINS)
    add_subdirectory(src/plugins)
endif()
