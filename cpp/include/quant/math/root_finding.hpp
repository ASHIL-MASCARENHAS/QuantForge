#pragma once

#include <functional>

namespace quantforge::math
{

    enum class RootStatus
    {
        Success,
        MaxIterations,
        InvalidBracket,
        ZeroDerivative
    };

    struct RootResult
    {
        double root{};
        int iterations{};
        RootStatus status{ RootStatus::Success };

        [[nodiscard]]
        bool converged() const noexcept
        {
            return status == RootStatus::Success;
        }
    };

    [[nodiscard]]
    RootResult bisection(
        const std::function<double(double)>& function,
        double lower,
        double upper,
        double tolerance = 1e-10,
        int max_iterations = 100
    );

    [[nodiscard]]
    RootResult newton_raphson(
        const std::function<double(double)>& function,
        const std::function<double(double)>& derivative,
        double initial_guess,
        double tolerance = 1e-10,
        int max_iterations = 100
    );

}