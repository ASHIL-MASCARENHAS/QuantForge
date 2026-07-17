cmake_minimum_required(VERSION 3.20)

project(
    QuantForge
    VERSION 0.1.0
    DESCRIPTION "High-performance derivatives pricing and risk analytics engine"
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# C++ Standard
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# QuantForge Core Library
# ---------------------------------------------------------------------------

add_library(
    quantforge_core
    STATIC
    cpp/src/version.cpp
)

target_include_directories(
    quantforge_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/cpp/include
)

# ---------------------------------------------------------------------------
# Compiler Warnings
# ---------------------------------------------------------------------------

if(MSVC)

    target_compile_options(
        quantforge_core
        PRIVATE
            /W4
            /permissive-
    )

else()

    target_compile_options(
        quantforge_core
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )

endif()

# ---------------------------------------------------------------------------
# Testing
# ---------------------------------------------------------------------------

include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.7.1
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(
        quantforge_tests
        tests/cpp/test_version.cpp
    )

    target_link_libraries(
        quantforge_tests
        PRIVATE
            quantforge_core
            Catch2::Catch2WithMain
    )

    include(Catch)

    catch_discover_tests(
        quantforge_tests
    )

endif()