#pragma once

#include <quant/instruments/option_type.hpp>

namespace quantforge
{

    /// Represents a European vanilla option contract.
    class EuropeanOption
    {
    public:

        EuropeanOption(
            OptionType option_type,
            double strike,
            double maturity
        ) noexcept
            : option_type_(option_type),
            strike_(strike),
            maturity_(maturity)
        {
        }

        [[nodiscard]]
        OptionType option_type() const noexcept
        {
            return option_type_;
        }

        [[nodiscard]]
        double strike() const noexcept
        {
            return strike_;
        }

        [[nodiscard]]
        double maturity() const noexcept
        {
            return maturity_;
        }

    private:

        OptionType option_type_;

        double strike_;

        double maturity_;
    };

} // namespace quantforge