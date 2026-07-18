#pragma once

namespace quantforge
{

    /// Market inputs required for option pricing.
    class MarketData
    {
    public:

        MarketData(
            double spot,
            double volatility,
            double risk_free_rate,
            double dividend_yield
        ) noexcept
            : spot_(spot),
            volatility_(volatility),
            risk_free_rate_(risk_free_rate),
            dividend_yield_(dividend_yield)
        {
        }

        [[nodiscard]]
        double spot() const noexcept
        {
            return spot_;
        }

        [[nodiscard]]
        double volatility() const noexcept
        {
            return volatility_;
        }

        [[nodiscard]]
        double risk_free_rate() const noexcept
        {
            return risk_free_rate_;
        }

        [[nodiscard]]
        double dividend_yield() const noexcept
        {
            return dividend_yield_;
        }

    private:

        double spot_;

        double volatility_;

        double risk_free_rate_;

        double dividend_yield_;
    };

} // namespace quantforge