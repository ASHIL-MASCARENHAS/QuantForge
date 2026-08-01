#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/pricers/binomial_tree_pricer.hpp>
#include <quant/instruments/european_option.hpp>
#include <quant/instruments/american_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("American put is worth at least European put")
{
    BinomialTreePricer pricer(500);

    EuropeanOption european{
        OptionType::Put,
        100.0,
        1.0
    };

    AmericanOption american{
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

    const auto euro =
        pricer.price(
            european,
            market
        );

    const auto amer =
        pricer.price(
            american,
            market
        );

    REQUIRE(
        amer.price >= euro.price
    );
}