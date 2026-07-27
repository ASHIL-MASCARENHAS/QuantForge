#include "quant/math/root_finding.hpp"

#include <cmath>

namespace quantforge::math
{

    RootResult bisection(
        const std::function<double(double)>& f,
        double lower,
        double upper,
        double tolerance,
        int max_iterations)
    {
        const double f_lower = f(lower);
        const double f_upper = f(upper);

        if (f_lower * f_upper > 0.0)
        {
            return {
                0.0,
                0,
                RootStatus::InvalidBracket
            };
        }

        double a = lower;
        double b = upper;

        for (int iteration = 1;
            iteration <= max_iterations;
            ++iteration)
        {
            const double midpoint = 0.5 * (a + b);
            const double value = f(midpoint);

            if (std::abs(value) < tolerance ||
                0.5 * (b - a) < tolerance)
            {
                return {
                    midpoint,
                    iteration,
                    RootStatus::Success
                };
            }

            if (f(a) * value < 0.0)
            {
                b = midpoint;
            }
            else
            {
                a = midpoint;
            }
        }

        return {
            0.5 * (a + b),
            max_iterations,
            RootStatus::MaxIterations
        };
    }

    RootResult newton_raphson(
        const std::function<double(double)>& function,
        const std::function<double(double)>& derivative,
        double initial_guess,
        double tolerance,
        int max_iterations)
    {
        double x = initial_guess;

        for (int iteration = 1;
            iteration <= max_iterations;
            ++iteration)
        {
            const double fx = function(x);

            if (std::abs(fx) < tolerance)
            {
                return {
                    x,
                    iteration,
                    RootStatus::Success
                };
            }

            const double dfx = derivative(x);

            if (std::abs(dfx) < 1e-14)
            {
                return {
                    x,
                    iteration,
                    RootStatus::ZeroDerivative
                };
            }

            x -= fx / dfx;
        }

        return {
            x,
            max_iterations,
            RootStatus::MaxIterations
        };
    }
}