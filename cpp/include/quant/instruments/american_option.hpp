#pragma once

#include <quant/instruments/option.hpp>

namespace quantforge
{

    class AmericanOption final : public Option
    {
    public:

        AmericanOption(
            OptionType option_type,
            double strike,
            double maturity
        ) noexcept;

        [[nodiscard]]
        double maturity() const noexcept;

    private:

        double maturity_;
    };

}