#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <cmath>

#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/black_scholes.hpp>
#include <quant/models/market_data.hpp>

using namespace quantforge;

TEST_CASE("Black-Scholes satisfies put-call parity")
{
    EuropeanOption call{
        OptionType::Call,
        100.0,
        1.0
    };

    EuropeanOption put{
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

    const double call_price =
        models::call_price(call, market);

    const double put_price =
        models::put_price(put, market);

    const double lhs =
        call_price - put_price;

    const double rhs =
        market.spot()
        * std::exp(-market.dividend_yield() * call.maturity())
        -
        call.strike()
        * std::exp(-market.risk_free_rate() * call.maturity());

    REQUIRE(lhs == Catch::Approx(rhs).margin(1e-10));
}