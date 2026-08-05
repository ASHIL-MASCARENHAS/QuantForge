#include <quant/benchmark/benchmark_runner.hpp>

#include <algorithm>
#include <chrono>
#include <limits>
#include <numeric>
#include <cmath>

namespace
{

    double median(
        std::vector<double> values
    )
    {
        std::sort(
            values.begin(),
            values.end()
        );

        const std::size_t middle =
            values.size() / 2;

        if (values.size() % 2 == 0)
        {
            return (
                values[middle - 1]
                +
                values[middle]
                ) / 2.0;
        }

        return values[middle];
    }

    double standard_deviation(
        const std::vector<double>& samples,
        double mean
    )
    {
        double variance = 0.0;

        for (double value : samples)
        {
            const double diff =
                value - mean;

            variance +=
                diff * diff;
        }

        variance /=
            static_cast<double>(
                samples.size()
                );

        return std::sqrt(
            variance
        );
    }

}

namespace quantforge
{

    BenchmarkRunner::BenchmarkRunner(
        std::size_t warmup,
        std::size_t measurements
    )
        : warmup_iterations_(warmup),
        measurement_iterations_(measurements)
    {
    }

    BenchmarkResult BenchmarkRunner::run(
        const BenchmarkCase& benchmark
    ) const
    {
        using clock = std::chrono::steady_clock;
        using microseconds = std::chrono::duration<double, std::micro>;

        BenchmarkResult result{};
        result.name = benchmark.name;
        result.iterations =
            measurement_iterations_;

        std::vector<double> samples;

        samples.reserve(
            measurement_iterations_
        );

        for (std::size_t i = 0;
            i < warmup_iterations_;
            ++i)
        {
            benchmark.task();
        }

        for (std::size_t i = 0; i < measurement_iterations_; ++i)
        {
            const auto start = clock::now();

            benchmark.task();

            const auto end = clock::now();

            const double elapsed =
                microseconds(end - start).count();

            samples.push_back(elapsed);
        }

        const double total =
            std::accumulate(
                samples.begin(),
                samples.end(),
                0.0
            );

        result.average_microseconds =
            total /
            static_cast<double>(
                samples.size()
                );

        const auto
            [min_it, max_it] =
            std::minmax_element(
                samples.begin(),
                samples.end()
            );

        result.minimum_microseconds =
            *min_it;

        result.maximum_microseconds =
            *max_it;

        result.median_microseconds =
            median(samples);

        result.standard_deviation_microseconds =
            standard_deviation(
                samples,
                result.average_microseconds
            );

        return result;
    }

}