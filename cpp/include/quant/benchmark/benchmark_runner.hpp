#pragma once

#include <vector>

#include <quant/benchmark/benchmark_case.hpp>
#include <quant/benchmark/benchmark_result.hpp>

namespace quantforge
{

    class BenchmarkRunner
    {
    public:

        BenchmarkResult run(
            const BenchmarkCase& benchmark,
            std::size_t iterations = 1000
        ) const;
    };

}