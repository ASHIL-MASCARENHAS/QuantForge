#pragma once

#include <string>
#include <cstddef>

namespace quantforge
{

    struct BenchmarkResult
    {
        std::string name;

        double average_microseconds{};

        double minimum_microseconds{};

        double maximum_microseconds{};

        std::size_t iterations{};
    };

}