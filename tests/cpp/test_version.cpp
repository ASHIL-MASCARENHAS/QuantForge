#include <catch2/catch_test_macros.hpp>

#include <quant/version.hpp>

TEST_CASE(
    "QuantForge reports the expected project version",
    "[version]"
)
{
    REQUIRE(
        quantforge::version() == "0.1.0"
    );
}