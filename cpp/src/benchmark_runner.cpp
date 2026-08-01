#include <quant/benchmark/benchmark_runner.hpp>

#include <algorithm>
#include <chrono>
#include <limits>
#include <numeric>

namespace quantforge
{

    BenchmarkResult BenchmarkRunner::run(
        const BenchmarkCase& benchmark,
        std::size_t iterations
    ) const
    {
        using clock = std::chrono::steady_clock;
        using microseconds = std::chrono::duration<double, std::micro>;

        BenchmarkResult result{};
        result.name = benchmark.name;
        result.iterations = iterations;

        double total = 0.0;
        double minimum = std::numeric_limits<double>::max();
        double maximum = 0.0;

        for (std::size_t i = 0; i < iterations; ++i)
        {
            const auto start = clock::now();

            benchmark.task();

            const auto end = clock::now();

            const double elapsed =
                microseconds(end - start).count();

            total += elapsed;

            minimum = std::min(minimum, elapsed);
            maximum = std::max(maximum, elapsed);
        }

        result.average_microseconds =
            total /
            static_cast<double>(iterations);

        result.minimum_microseconds = minimum;
        result.maximum_microseconds = maximum;

        return result;
    }

}