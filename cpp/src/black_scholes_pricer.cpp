#include <quant/pricers/black_scholes_pricer.hpp>

#include <quant/models/black_scholes.hpp>

namespace quantforge
{

    PricingResult BlackScholesPricer::price(
        const EuropeanOption& option,
        const MarketData& market
    ) const noexcept
    {
        PricingResult result{};

        if (option.option_type() == OptionType::Call)
        {
            result.price =
                models::call_price(option, market);
        }
        else
        {
            result.price =
                models::put_price(option, market);
        }

        return result;
    }

} // namespace quantforge