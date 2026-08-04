cmake_minimum_required(VERSION 3.25)

project(
    QuantForge
    VERSION 0.1.0
    DESCRIPTION "High-performance derivatives pricing and risk analytics engine"
    LANGUAGES CXX
)

# ============================================================================
# Project Options
# ============================================================================

option(
    QUANTFORGE_BUILD_TESTS
    "Build QuantForge unit tests"
    ON
)

# ============================================================================
# Core Library
# ============================================================================
add_library(
    quantforge_core
    STATIC
    cpp/src/version.cpp
    cpp/src/black_scholes.cpp
    cpp/src/black_scholes_pricer.cpp
    cpp/src/root_finding.cpp
    cpp/src/greeks.cpp
    cpp/src/finite_difference_greeks.cpp
    cpp/src/implied_volatility_solver.cpp
    cpp/src/binomial_tree_pricer.cpp
    cpp/src/american_option.cpp
    cpp/src/benchmark_runner.cpp
    cpp/src/csv_writer.cpp
)

target_include_directories(
    quantforge_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/cpp/include
)

target_compile_features(
    quantforge_core
    PUBLIC
        cxx_std_23
)

# ============================================================================
# Python / pybind11
# ============================================================================

set(PYBIND11_FINDPYTHON ON)

find_package(
    Python
    REQUIRED
    COMPONENTS
        Interpreter
        Development
)

find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(
    quantforge
    python/bindings.cpp
)

target_link_libraries(
    quantforge
    PRIVATE
        quantforge_core
)

target_compile_features(
    quantforge
    PRIVATE
        cxx_std_23
)

# ============================================================================
# Compiler Configuration
# ============================================================================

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

# ============================================================================
# Testing
# ============================================================================

if(QUANTFORGE_BUILD_TESTS)

    include(CTest)
    enable_testing()

    include(FetchContent)

    FetchContent_Declare(
        Catch2
        URL
            https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.tar.gz
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(
        quantforge_tests
        tests/cpp/test_version.cpp
        tests/cpp/test_normal_distribution.cpp
        tests/cpp/test_black_scholes_math.cpp
        tests/cpp/test_black_scholes_pricing.cpp
        tests/cpp/test_black_scholes_pricer.cpp
        tests/cpp/test_put_call_parity.cpp
        tests/cpp/test_delta.cpp
        tests/cpp/test_greek_validation.cpp
        tests/cpp/test_root_finding.cpp
        tests/cpp/test_greeks.cpp
        tests/cpp/test_implied_volatility.cpp
        tests/cpp/test_american_binomial.cpp
        tests/cpp/test_american_vs_european.cpp
        tests/cpp/test_call_equivalence.cpp
    )

    target_link_libraries(
        quantforge_tests
        PRIVATE
            quantforge_core
            Catch2::Catch2WithMain
    )

    target_compile_features(
        quantforge_tests
        PRIVATE
            cxx_std_23
    )

    if(MSVC)

        target_compile_options(
            quantforge_tests
            PRIVATE
                /W4
                /permissive-
        )

    else()

        target_compile_options(
            quantforge_tests
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )

    endif()

    list(
        APPEND CMAKE_MODULE_PATH
        ${catch2_SOURCE_DIR}/extras
    )

    include(Catch)

    catch_discover_tests(
        quantforge_tests
    )

endif()

add_executable(
    quantforge_benchmarks
    benchmarks/main.cpp
    benchmarks/benchmark_black_scholes.cpp
    benchmarks/benchmark_binomial.cpp
    benchmarks/benchmark_convergence.cpp
)

target_link_libraries(
    quantforge_benchmarks
    PRIVATE
    quantforge_core
)