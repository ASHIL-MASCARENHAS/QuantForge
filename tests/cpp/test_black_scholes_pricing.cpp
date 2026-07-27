#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/black_scholes.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("Black-Scholes call price benchmark")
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
        models::call_price(option, market)
        ==
        Catch::Approx(10.450583572185565).margin(1e-9)
    );
}

TEST_CASE("Black-Scholes put price benchmark")
{
    EuropeanOption option{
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

    REQUIRE(
        models::put_price(option, market)
        ==
        Catch::Approx(5.573526022256971).margin(1e-9)
    );
}