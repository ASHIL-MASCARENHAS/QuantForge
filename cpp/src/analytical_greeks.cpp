#include <quant/greeks/analytical_greeks.hpp>

#include <cmath>

#include <quant/math/normal_distribution.hpp>
#include <quant/models/black_scholes.hpp>
#include <quant/instruments/option_type.hpp>

namespace quantforge::greeks
{

    double delta(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        const double d1 =
            models::d1(option, market);

        const double discount =
            std::exp(
                -market.dividend_yield()
                *
                option.maturity());

        if (option.option_type() == OptionType::Call)
        {
            return
                discount
                *
                math::normal_cdf(d1);
        }

        return
            discount
            *
            (math::normal_cdf(d1) - 1.0);
    }

}