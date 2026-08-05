#pragma once

#include <cstddef>
#include <string>

namespace quantforge
{

    struct BenchmarkResult
    {
        std::string name;

        std::size_t steps{};
        std::size_t iterations{};

        double average_microseconds{};
        double median_microseconds{};
        double stddev_microseconds{};
        double standard_deviation_microseconds{};

        double minimum_microseconds{};
        double maximum_microseconds{};

        double value{};
        double reference{};
        double absolute_error{};
    };

}