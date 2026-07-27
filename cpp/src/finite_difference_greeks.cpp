#include <quant/greeks/finite_difference_greeks.hpp>

namespace quantforge::greeks
{

    double delta_fd(
        const PricingEngine& engine,
        const EuropeanOption& option,
        const MarketData& market,
        double h
    )
    {
        const MarketData up{
            market.spot() + h,
            market.volatility(),
            market.risk_free_rate(),
            market.dividend_yield()
        };

        const MarketData down{
            market.spot() - h,
            market.volatility(),
            market.risk_free_rate(),
            market.dividend_yield()
        };

        const double price_up =
            engine.price(option, up).price;

        const double price_down =
            engine.price(option, down).price;

        return (price_up - price_down) / (2.0 * h);
    }

} // namespace quantforge::greeks