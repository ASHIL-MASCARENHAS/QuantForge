#pragma once

#include "quant/instruments/european_option.hpp"
#include <quant/models/market_data.hpp>

namespace quantforge::greeks
{

    struct Greeks
    {
        double delta{};
        double gamma{};
        double theta{};
        double vega{};
        double rho{};
    };

    [[nodiscard]]
    Greeks calculate(
        const EuropeanOption& option,
        const MarketData& market
    );

}