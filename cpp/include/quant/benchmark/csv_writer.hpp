#pragma once

#include <string>
#include <vector>

#include <quant/benchmark/benchmark_result.hpp>

namespace quantforge
{

    class CsvWriter
    {
    public:

        void write(
            const std::string& filename,
            const std::vector<BenchmarkResult>& results
        ) const;
    };

}