#pragma once

#include "quant/core/market_data.hpp"
#include "quant/instruments/european_option.hpp"

namespace quantforge::calibration
{

    double implied_volatility(
        const EuropeanOption& option,
        const MarketData& market,
        double market_price);

}