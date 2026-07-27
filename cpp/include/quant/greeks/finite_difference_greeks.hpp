#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>
#include <quant/pricers/pricing_engine.hpp>

namespace quantforge::greeks
{

    [[nodiscard]]
    double delta_fd(
        const PricingEngine& engine,
        const EuropeanOption& option,
        const MarketData& market,
        double h = 1e-4
    );

} // namespace quantforge::greeks