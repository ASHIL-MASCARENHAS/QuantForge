#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/volatility/implied_volatility_solver.hpp>
#include <quant/pricers/black_scholes_pricer.hpp>

using namespace quantforge;

TEST_CASE("Reject impossible call price")
{
    BlackScholesPricer engine;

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

    ImpliedVolatilitySolver solver;

    auto result =
        solver.solve(
            200.0,
            engine,
            option,
            market
        );

    REQUIRE(
        result.status ==
        math::RootStatus::InvalidBracket
    );

    REQUIRE_FALSE(
        result.used_bisection
    );
}

TEST_CASE("Recover implied volatility from Black-Scholes price")
{
    BlackScholesPricer engine;

    EuropeanOption option{
        OptionType::Call,
        100.0,
        1.0
    };

    constexpr double true_volatility = 0.20;

    MarketData market{
        100.0,
        true_volatility,
        0.05,
        0.00
    };

    const double market_price =
        engine.price(option, market).price;

    ImpliedVolatilitySolver solver;

    auto result =
        solver.solve(
            market_price,
            engine,
            option,
            market
        );

    REQUIRE(
        result.status ==
        math::RootStatus::Success
    );

    REQUIRE(
        result.volatility ==
        Catch::Approx(true_volatility).margin(1e-8)
    );

    REQUIRE_FALSE(
        result.used_bisection
    );
}