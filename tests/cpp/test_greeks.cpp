#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <quant/greeks/greeks.hpp>
#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("Analytical Black-Scholes Greeks")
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

    auto greeks =
    quantforge::greeks::calculate(
        option,
        market);

    REQUIRE(greeks.delta ==
        Catch::Approx(0.636830651).epsilon(1e-6));
    REQUIRE(greeks.gamma ==
        Catch::Approx(0.018762017).epsilon(1e-6));
    REQUIRE(greeks.vega ==
        Catch::Approx(37.52403469).epsilon(1e-6));
    REQUIRE(greeks.theta ==
        Catch::Approx(-6.414028).epsilon(1e-6));
    REQUIRE(greeks.rho ==
        Catch::Approx(53.232482).epsilon(1e-6));

}
