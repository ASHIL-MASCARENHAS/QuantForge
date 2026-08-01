#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/pricers/binomial_tree_pricer.hpp>

using namespace quantforge;

TEST_CASE("American call equals European call without dividends")
{
    BinomialTreePricer pricer(1000);

    EuropeanOption european{
        OptionType::Call,
        100.0,
        1.0
    };

    AmericanOption american{
        OptionType::Call,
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
        amer.price ==
        Catch::Approx(euro.price)
        .margin(1e-6)
    );
}