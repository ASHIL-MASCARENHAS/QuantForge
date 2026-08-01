#pragma once

#include <functional>
#include <string>

namespace quantforge
{

    struct BenchmarkCase
    {
        std::string name;

        std::function<void()> task;
    };

}