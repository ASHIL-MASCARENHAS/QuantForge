#include <quant/models/black_scholes.hpp>
#include <quant/math/normal_distribution.hpp>

#include <cmath>

namespace quantforge::models
{

    BlackScholesTerms calculate_terms(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        const double d1_value = d1(option, market);

        return {
            d1_value,
            d1_value -
                market.volatility() *
                std::sqrt(option.maturity())
        };
    }

    double d1(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        const double S = market.spot();
        const double K = option.strike();
        const double sigma = market.volatility();
        const double r = market.risk_free_rate();
        const double q = market.dividend_yield();
        const double T = option.maturity();

        const double numerator =
            std::log(S / K)
            + (r - q + 0.5 * sigma * sigma) * T;

        const double denominator =
            sigma * std::sqrt(T);

        return numerator / denominator;
    }

    double d2(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        return d1(option, market)
            - market.volatility()
            * std::sqrt(option.maturity());
    }

    double call_price(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        const double S = market.spot();
        const double K = option.strike();
        const double r = market.risk_free_rate();
        const double q = market.dividend_yield();
        const double T = option.maturity();

        const auto terms =
            calculate_terms(option, market);

        return
            S * std::exp(-q * T)
            * quantforge::math::normal_cdf(terms.d1)
            -
            K * std::exp(-r * T)
            * quantforge::math::normal_cdf(terms.d2);
    }

    double put_price(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept
    {
        const double S = market.spot();
        const double K = option.strike();
        const double r = market.risk_free_rate();
        const double q = market.dividend_yield();
        const double T = option.maturity();

        const auto terms =
            calculate_terms(option, market);

        return
            K * std::exp(-r * T)
            * quantforge::math::normal_cdf(-terms.d2)
            -
            S * std::exp(-q * T)
            * quantforge::math::normal_cdf(-terms.d1);
    }

} // namespace quantforge::models