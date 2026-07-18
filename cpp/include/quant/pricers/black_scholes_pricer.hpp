#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>
#include <quant/pricers/pricing_result.hpp>

namespace quantforge
{

    /// Analytical Black-Scholes option pricer.
    class BlackScholesPricer
    {
    public:

        [[nodiscard]]
        PricingResult price(
            const EuropeanOption& option,
            const MarketData& market
        ) const noexcept;
    };

} // namespace quantforge