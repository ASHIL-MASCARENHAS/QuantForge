#include <quant/volatility/implied_volatility_solver.hpp>

#include <quant/math/root_finding.hpp>
#include <quant/greeks/greeks.hpp>
#include <quant/models/market_data.hpp>

#include <cmath>

namespace
{

    double discounted_spot(
        const quantforge::MarketData& market,
        double T
    )
    {
        return market.spot() *
            std::exp(
                -market.dividend_yield() * T
            );
    }

    double discounted_strike(
        const quantforge::MarketData& market,
        const quantforge::EuropeanOption& option
    )
    {
        return option.strike() *
            std::exp(
                -market.risk_free_rate() *
                option.maturity()
            );
    }

}

namespace quantforge
{

    ImpliedVolatilityResult
        ImpliedVolatilitySolver::solve(
            double market_price,
            const PricingEngine& engine,
            const EuropeanOption& option,
            const MarketData& market
        ) const
    {
        const double spotPV =
            discounted_spot(
                market,
                option.maturity()
            );

        const double strikePV =
            discounted_strike(
                market,
                option
            );

        double lower{};
        double upper{};

        if (option.option_type() == OptionType::Call)
        {
            lower = std::max(
                spotPV - strikePV,
                0.0
            );

            upper = spotPV;
        }
        else
        {
            lower = std::max(
                strikePV - spotPV,
                0.0
            );

            upper = strikePV;
        }

        if (market_price < lower ||
            market_price > upper)
        {
            return {
                0.0,
                0,
                math::RootStatus::InvalidBracket,
                false
            };
        }
        
        auto objective =
            [&](double sigma)
            {
                MarketData trial_market{
                    market.spot(),
                    sigma,
                    market.risk_free_rate(),
                    market.dividend_yield()
                };

                return engine.price(option, trial_market).price
                    - market_price;
            };

        auto derivative =
            [&](double sigma)
            {
                MarketData trial_market{
                    market.spot(),
                    sigma,
                    market.risk_free_rate(),
                    market.dividend_yield()
                };

                return greeks::calculate(
                    option,
                    trial_market
                ).vega;
            };

        constexpr double initial_guess = 0.20;

        auto root =
            math::newton_raphson(
                objective,
                derivative,
                initial_guess,
                1e-10,
                100
            );

        if (root.status ==
            math::RootStatus::Success)
        {
            return {
                root.root,
                root.iterations,
                root.status,
                false
            };
        }

        root =
            math::bisection(
                objective,
                0.0001,
                5.0,
                1e-10,
                200
            );

        return {
            root.root,
            root.iterations,
            root.status,
            true
        };
    }

} // namespace quantforge