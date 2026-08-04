#include <quant/benchmark/benchmark_runner.hpp>

#include <algorithm>
#include <chrono>
#include <limits>
#include <numeric>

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

        result.minimum_microseconds = minimum;
        result.maximum_microseconds = maximum;

        return result;
    }

}