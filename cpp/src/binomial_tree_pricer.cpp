#include <quant/pricers/binomial_tree_pricer.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{

    double intrinsic_value(
        quantforge::OptionType type,
        double stock_price,
        double strike
    )
    {
        if (type == quantforge::OptionType::Call)
        {
            return std::max(
                stock_price - strike,
                0.0
            );
        }

        return std::max(
            strike - stock_price,
            0.0
        );
    }

} // anonymous namespace

namespace quantforge
{

    BinomialTreePricer::BinomialTreePricer(
        std::size_t steps
    )
        : steps_(steps)
    {
    }

    PricingResult
        BinomialTreePricer::price(
            const EuropeanOption& option,
            const MarketData& market
        ) const noexcept
    {
        PricingResult result{};

        const double dt =
            option.maturity() /
            static_cast<double>(steps_);

        const double u =
            std::exp(
                market.volatility() *
                std::sqrt(dt)
            );

        const double d =
            1.0 / u;

        const double growth =
            std::exp(
                (
                    market.risk_free_rate()
                    -
                    market.dividend_yield()
                    ) * dt
            );

        const double p =
            (growth - d) /
            (u - d);

        if (p < 0.0 || p > 1.0)
        {
            return result;
        }

        std::vector<double> option_values(
            steps_ + 1
        );

        for (std::size_t i = 0; i <= steps_; ++i)
        {
            const double stock_price =
                market.spot()
                *
                std::pow(
                    u,
                    static_cast<double>(steps_ - i)
                )
                *
                std::pow(
                    d,
                    static_cast<double>(i)
                );

            option_values[i] =
                intrinsic_value(
                    option.option_type(),
                    stock_price,
                    option.strike()
                );
        }

        const double discount =
            std::exp(
                -market.risk_free_rate() * dt
            );

        for (std::size_t step = steps_;
            step > 0;
            --step)
        {
            for (std::size_t i = 0;
                i < step;
                ++i)
            {
                option_values[i] =
                    discount *
                    (
                        p * option_values[i]
                        +
                        (1.0 - p) *
                        option_values[i + 1]
                        );
            }
        }

        result.price =
            option_values.front();

        return result;
    }

    PricingResult
        BinomialTreePricer::price(
            const AmericanOption& option,
            const MarketData& market
        ) const noexcept
    {
        PricingResult result{};

        const double dt =
            option.maturity() /
            static_cast<double>(steps_);

        const double u =
            std::exp(
                market.volatility() *
                std::sqrt(dt)
            );

        const double d =
            1.0 / u;

        const double growth =
            std::exp(
                (
                    market.risk_free_rate()
                    -
                    market.dividend_yield()
                    ) * dt
            );

        const double p =
            (growth - d) /
            (u - d);

        if (p < 0.0 || p > 1.0)
        {
            return result;
        }

        std::vector<double> option_values(
            steps_ + 1
        );

        for (std::size_t i = 0; i <= steps_; ++i)
        {
            const double stock_price =
                market.spot()
                *
                std::pow(
                    u,
                    static_cast<double>(steps_ - i)
                )
                *
                std::pow(
                    d,
                    static_cast<double>(i)
                );

            option_values[i] =
                intrinsic_value(
                    option.option_type(),
                    stock_price,
                    option.strike()
                );
        }

        const double discount =
            std::exp(
                -market.risk_free_rate() * dt
            );

        for (std::size_t step = steps_;
            step > 0;
            --step)
        {
            for (std::size_t i = 0;
                i < step;
                ++i)
            {
                const double continuation =
                    discount *
                    (
                        p * option_values[i]
                        +
                        (1.0 - p) *
                        option_values[i + 1]
                        );
                const double stock_price =
                    market.spot()
                    *
                    std::pow(
                        u,
                        static_cast<double>(step - 1 - i)
                    )
                    *
                    std::pow(
                        d,
                        static_cast<double>(i)
                    );
                const double exercise =
                    intrinsic_value(
                        option.option_type(),
                        stock_price,
                        option.strike()
                    );
                option_values[i] =
                    std::max(
                        continuation,
                        exercise
                    );
            }
        }

        result.price =
            option_values.front();

        return result;
    }



}