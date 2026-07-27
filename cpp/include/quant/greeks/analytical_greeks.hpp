#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>

namespace quantforge::greeks
{

    [[nodiscard]]
    double delta(
        const EuropeanOption&,
        const MarketData&
    ) noexcept;

    [[nodiscard]]
    double gamma(
        const EuropeanOption&,
        const MarketData&
    ) noexcept;

    [[nodiscard]]
    double vega(
        const EuropeanOption&,
        const MarketData&
    ) noexcept;

    [[nodiscard]]
    double theta(
        const EuropeanOption&,
        const MarketData&
    ) noexcept;

    [[nodiscard]]
    double rho(
        const EuropeanOption&,
        const MarketData&
    ) noexcept;

}