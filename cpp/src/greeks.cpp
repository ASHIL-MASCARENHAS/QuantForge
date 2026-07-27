#include <quant/greeks/greeks.hpp>

#include <quant/math/normal_distribution.hpp>
#include <quant/models/black_scholes.hpp>

#include <cmath>

namespace quantforge::greeks
{

    Greeks calculate(
        const EuropeanOption& option,
        const MarketData& market
    )
    {
        Greeks greeks{};

        const auto terms = quantforge::models::calculate_terms(option, market);

        const double d1 = terms.d1;
        const double d2 = terms.d2;

        const double S = market.spot();
        const double K = option.strike();
        const double r = market.risk_free_rate();
        const double q = market.dividend_yield();
        const double sigma = market.volatility();
        const double T = option.maturity();

        if (option.option_type() == OptionType::Call)
        {
            greeks.delta =
                std::exp(-q * T) *
                quantforge::math::normal_cdf(d1);

            greeks.theta =
                -S * std::exp(-q * T) *
                quantforge::math::normal_pdf(d1) *
                sigma /
                (2.0 * std::sqrt(T))
                - r * K * std::exp(-r * T) *
                quantforge::math::normal_cdf(d2)
                + q * S * std::exp(-q * T) *
                quantforge::math::normal_cdf(d1);

            greeks.rho =
                K * T *
                std::exp(-r * T) *
                quantforge::math::normal_cdf(d2);
        }
        else
        {
            greeks.delta =
                std::exp(-q * T) *
                (quantforge::math::normal_cdf(d1) - 1.0);

            greeks.theta =
                -S * std::exp(-q * T) *
                quantforge::math::normal_pdf(d1) *
                sigma /
                (2.0 * std::sqrt(T))
                + r * K * std::exp(-r * T) *
                quantforge::math::normal_cdf(-d2)
                - q * S * std::exp(-q * T) *
                quantforge::math::normal_cdf(-d1);

            greeks.rho =
                -K * T *
                std::exp(-r * T) *
                quantforge::math::normal_cdf(-d2);
        }

        greeks.gamma =
            std::exp(-q * T) *
            quantforge::math::normal_pdf(d1) /
            (S * sigma * std::sqrt(T));

        greeks.vega =
            S *
            std::exp(-q * T) *
            quantforge::math::normal_pdf(d1) *
            std::sqrt(T);

        return greeks;
    }

} // namespace quantforge::greeks