#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>
#include <quant/pricers/pricing_engine.hpp>
#include <quant/math/root_finding.hpp>

namespace quantforge
{
    struct ImpliedVolatilityResult
    {
        double volatility{};

        int iterations{};

        math::RootStatus status{
            math::RootStatus::MaxIterations
        };

        bool used_bisection{};
    };

    class ImpliedVolatilitySolver
    {
    public:

        [[nodiscard]]
        ImpliedVolatilityResult solve(
            double market_price,
            const PricingEngine& engine,
            const EuropeanOption& option,
            const MarketData& market
        ) const;
    };

} // namespace quantforge