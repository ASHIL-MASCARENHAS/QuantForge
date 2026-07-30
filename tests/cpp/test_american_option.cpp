#include <catch2/catch_test_macros.hpp>

#include <quant/instruments/american_option.hpp>

using namespace quantforge;

TEST_CASE("AmericanOption stores contract data")
{
    AmericanOption option{
        OptionType::Put,
        100.0,
        1.0
    };

    REQUIRE(option.option_type() == OptionType::Put);
    REQUIRE(option.strike() == 100.0);
    REQUIRE(option.maturity() == 1.0);
}