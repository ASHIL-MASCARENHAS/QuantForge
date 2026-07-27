#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

//#include <quant/greeks/analytical_greeks.hpp>
#include <quant/greeks/greeks.hpp>
#include <quant/greeks/finite_difference_greeks.hpp>
#include <quant/pricers/black_scholes_pricer.hpp>

using namespace quantforge;

TEST_CASE("Analytical delta matches finite-difference delta")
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

    const auto analytical =
        greeks::calculate(option, market);

    const double numerical =
        greeks::delta_fd(
            engine,
            option,
            market);

    REQUIRE(
        analytical.delta ==
        Catch::Approx(numerical).margin(1e-6)
    );
}