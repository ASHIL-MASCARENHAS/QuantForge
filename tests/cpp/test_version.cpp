#include <catch2/catch_test_macros.hpp>

#include <cstring>

#include <quant/version.hpp>

TEST_CASE("QuantForge reports the expected project version")
{
    REQUIRE(
        std::strcmp(quantforge::version(), "0.1.0") == 0
    );
}