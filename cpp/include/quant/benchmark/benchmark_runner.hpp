#pragma once

#include <cstddef>
#include <functional>
#include <vector>

#include <quant/benchmark/benchmark_case.hpp>
#include <quant/benchmark/benchmark_result.hpp>

namespace quantforge
{

    class BenchmarkRunner
    {
    public:

        BenchmarkRunner(
            std::size_t warmup = 100,
            std::size_t measurements = 1000
        );

        [[nodiscard]]
        BenchmarkResult run(
            const BenchmarkCase& benchmark
        ) const;

    private:

        std::size_t warmup_iterations_;
        std::size_t measurement_iterations_;
    };

}