#include <quant/pricers/black_scholes_pricer.hpp>

namespace quantforge
{

    PricingResult BlackScholesPricer::price(
        const EuropeanOption&,
        const MarketData&
    ) const noexcept
    {
        return {};
    }

} // namespace quantforge