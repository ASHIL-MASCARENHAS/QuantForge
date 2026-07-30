#pragma once

#include <cstddef>
#include <quant/pricers/pricing_engine.hpp>
#include <quant/instruments/american_option.hpp>

namespace quantforge
{

    class BinomialTreePricer final : public PricingEngine
    {
    public:

        explicit BinomialTreePricer(
            std::size_t steps = 200
        );

        [[nodiscard]]
        PricingResult price(
            const EuropeanOption& option,
            const MarketData& market
        ) const noexcept override;

        PricingResult price(
            const AmericanOption& option,
            const MarketData& market
        ) const noexcept;

    private:

        std::size_t steps_;
    };

}