#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>
#include <quant/pricers/pricing_result.hpp>

namespace quantforge
{

    class PricingEngine
    {
    public:

        virtual ~PricingEngine() = default;

        [[nodiscard]]
        virtual PricingResult price(
            const EuropeanOption& option,
            const MarketData& market
        ) const noexcept = 0;
    };

} // namespace quantforge