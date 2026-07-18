#pragma once

#include <numbers>

namespace quantforge::math
{

    /// Mathematical constants used throughout QuantForge.

    inline constexpr double pi = std::numbers::pi_v<double>;

    inline constexpr double sqrt_two = std::numbers::sqrt2_v<double>;

    inline constexpr double inverse_sqrt_two =
        1.0 / std::numbers::sqrt2_v<double>;

}