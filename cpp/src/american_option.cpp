#include <quant/instruments/american_option.hpp>

namespace quantforge
{

    AmericanOption::AmericanOption(
        OptionType option_type,
        double strike,
        double maturity
    )noexcept
        : Option(option_type, strike),
        maturity_(maturity)
    {
    }

    double AmericanOption::maturity() const noexcept
    {
        return maturity_;
    }

}