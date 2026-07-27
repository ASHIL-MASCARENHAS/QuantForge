#pragma once

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>

namespace quantforge::models
{

    struct BlackScholesTerms
    {
        double d1{};
        double d2{};
    };

    [[nodiscard]]
    BlackScholesTerms calculate_terms(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept;

    [[nodiscard]]
    double d1(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept;

    [[nodiscard]]
    double d2(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept;

    [[nodiscard]]
    double call_price(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept;

    [[nodiscard]]
    double put_price(
        const EuropeanOption& option,
        const MarketData& market
    ) noexcept;

} // namespace quantforge::models