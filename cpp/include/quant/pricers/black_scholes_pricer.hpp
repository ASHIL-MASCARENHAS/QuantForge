#pragma once

#include <quant/pricers/pricing_engine.hpp>

namespace quantforge
{

    class BlackScholesPricer final : public PricingEngine
    {
    public:

        [[nodiscard]]
        PricingResult price(
            const EuropeanOption& option,
            const MarketData& market
        ) const noexcept override;
    };

} // namespace quantforge