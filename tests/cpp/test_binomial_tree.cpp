#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/pricers/binomial_tree_pricer.hpp>
#include <quant/pricers/black_scholes_pricer.hpp>

using namespace quantforge;

TEST_CASE("BinomialTreePricer constructs")
{
    BinomialTreePricer engine{ 100 };

    EuropeanOption option{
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

    auto result =
        engine.price(
            option,
            market
        );

    REQUIRE(result.price == 0.0);
}

TEST_CASE("CRR pricer returns finite value")
{
    BinomialTreePricer engine{ 100 };

    EuropeanOption option{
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

    auto result =
        engine.price(option, market);

    REQUIRE(result.price == 0.0);
}

TEST_CASE("CRR converges toward Black-Scholes")
{
    BlackScholesPricer bs;
    BinomialTreePricer crr{ 1000 };

    EuropeanOption option{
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

    const double bs_price =
        bs.price(option, market).price;

    const double crr_price =
        crr.price(option, market).price;

    REQUIRE(
        crr_price ==
        Catch::Approx(bs_price).margin(1e-2)
    );
}