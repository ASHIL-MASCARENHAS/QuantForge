#pragma once

namespace quantforge
{

    /// Stores the output of an option pricing model.
    struct PricingResult
    {
        double price{};

        double delta{};

        double gamma{};

        double vega{};

        double theta{};

        double rho{};
    };

} // namespace quantforge