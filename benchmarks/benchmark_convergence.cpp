#include "include/benchmark_registry.hpp"

#include <quant/benchmark/benchmark_runner.hpp>
#include <quant/benchmark/csv_writer.hpp>

#include <quant/pricers/black_scholes_pricer.hpp>
#include <quant/pricers/binomial_tree_pricer.hpp>

#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>

#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

namespace quantforge
{

    void run_convergence()
    {
        BlackScholesPricer bs;

        EuropeanOption option{
            OptionType::Call,
            100.0,
            1.0
        };

        MarketData market{
            100.0,
            0.20,
            0.05,
            0.00
        };

        const double reference =
            bs.price(
                option,
                market
            ).price;

        const std::vector<std::size_t> steps{
            25,
            50,
            100,
            250,
            500,
            1000,
            2000
        };

        std::vector<BenchmarkResult> results;

        using clock = std::chrono::steady_clock;
        using microseconds =
            std::chrono::duration<double, std::micro>;

        for (auto n : steps)
        {
            BinomialTreePricer tree(n);

            const auto start =
                clock::now();

            auto pricing =
                tree.price(
                    option,
                    market
                );

            const auto end =
                clock::now();

            BenchmarkResult result{};

            result.name =
                "Binomial(" +
                std::to_string(n) +
                ")";

            result.steps = n;

            result.iterations = 1;

            const double elapsed =
                microseconds(end - start).count();

            result.average_microseconds = elapsed;
            result.minimum_microseconds = elapsed;
            result.maximum_microseconds = elapsed;

            result.value =
                pricing.price;

            result.reference =
                reference;

            result.absolute_error =
                std::abs(
                    pricing.price -
                    reference
                );

            results.push_back(result);

            std::cout
                << n
                << " steps -> "
                << pricing.price
                << " error="
                << result.absolute_error
                << '\n';
        }

        CsvWriter writer;

        writer.write(
            "benchmarks/results/convergence.csv",
            results
        );
    }



}