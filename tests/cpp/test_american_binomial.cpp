#include <catch2/catch_test_macros.hpp>

#include <quant/pricers/binomial_tree_pricer.hpp>
#include <quant/instruments/american_option.hpp>

using namespace quantforge;

TEST_CASE("American binomial pricer returns non-negative price")
{
    BinomialTreePricer pricer;

    AmericanOption option{
        OptionType::Put,
        100.0,
        1.0
    };

    MarketData market{
        100.0,
        0.20,
        0.05,
        0.00
    };

    auto result =
        pricer.price(
            option,
            market
        );

    REQUIRE(result.price >= 0.0);
}