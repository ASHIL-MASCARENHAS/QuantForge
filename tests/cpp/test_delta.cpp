#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

//#include <quant/greeks/analytical_greeks.hpp>
#include <quant/greeks/greeks.hpp>
#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("Analytical call delta benchmark")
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

    const auto g =
        greeks::calculate(option, market);

    REQUIRE(
        g.delta ==
        Catch::Approx(0.6368306512).margin(1e-9)
    );
}