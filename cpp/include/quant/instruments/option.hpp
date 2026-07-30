#pragma once

#include <quant/instruments/option_type.hpp>

namespace quantforge
{

    class Option
    {
    public:

        virtual ~Option() = default;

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

    protected:

        Option(
            OptionType option_type,
            double strike
        ) noexcept
            : option_type_(option_type),
            strike_(strike)
        {
        }

    private:

        OptionType option_type_;
        double strike_;
    };

}