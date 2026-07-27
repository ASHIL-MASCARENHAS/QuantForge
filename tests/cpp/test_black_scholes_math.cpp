#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/black_scholes.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("Black-Scholes d1 and d2 benchmark")
{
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

    REQUIRE(
        quantforge::models::d1(option, market)
        ==
        Catch::Approx(0.35).margin(1e-10)
    );

    REQUIRE(
        quantforge::models::d2(option, market)
        ==
        Catch::Approx(0.15).margin(1e-10)
    );
}