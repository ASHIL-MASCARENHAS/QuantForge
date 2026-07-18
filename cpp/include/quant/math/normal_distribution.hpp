#pragma once

#include <cmath>

namespace quantforge::math
{

    /// Standard normal probability density function.
    [[nodiscard]]
    inline double normal_pdf(double x) noexcept
    {
        constexpr double inv_sqrt_two_pi =
            0.39894228040143267793994605993438;

        return inv_sqrt_two_pi *
            std::exp(-0.5 * x * x);
    }

    /// Standard normal cumulative distribution function.
    [[nodiscard]]
    inline double normal_cdf(double x) noexcept
    {
        return 0.5 *
            std::erfc(-x / std::sqrt(2.0));
    }

}