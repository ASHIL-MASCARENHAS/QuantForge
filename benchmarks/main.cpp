#include "include/benchmark_registry.hpp"

#include <iostream>
#include <string>

int main(
    int argc,
    char* argv[]
)
{
    if (argc < 2)
    {
        std::cout
            << "Usage:\n\n"

            << "quantforge_benchmarks black-scholes\n"

            << "quantforge_benchmarks binomial\n"

            << "quantforge_benchmarks convergence\n";

        return 0;
    }

    std::string mode = argv[1];

    if (mode == "black-scholes")
    {
        quantforge::run_black_scholes();
    }
    else if (mode == "binomial")
    {
        quantforge::run_binomial();
    }
    else if (mode == "convergence")
    {
        quantforge::run_convergence();
    }
    else
    {
        std::cout
            << "Unknown benchmark\n";
    }
}