#include <quant/benchmark/benchmark_runner.hpp>
#include <quant/benchmark/csv_writer.hpp>

#include <quant/pricers/black_scholes_pricer.hpp>
#include <quant/instruments/european_option.hpp>
#include <quant/models/market_data.hpp>

#include <iostream>
#include <vector>

using namespace quantforge;

namespace quantforge
{

    void run_black_scholes()
    {
        BlackScholesPricer pricer;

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

        BenchmarkCase benchmark{
            "Black-Scholes",
            [&]()
            {
                pricer.price(
                    option,
                    market
                );
            }
        };

        BenchmarkRunner runner;

        auto result =
            runner.run(
                benchmark
            );

        auto pricing =
            pricer.price(
                option,
                market
            );

        result.value = pricing.price;
        result.reference = pricing.price;
        result.absolute_error = 0.0;

        std::cout
            << "Model: "
            << result.name
            << '\n';

        std::cout
            << "Average (us): "
            << result.average_microseconds
            << '\n';

        std::cout
            << "Minimum (us): "
            << result.minimum_microseconds
            << '\n';

        std::cout
            << "Maximum (us): "
            << result.maximum_microseconds
            << '\n';

        CsvWriter writer;

        writer.write(
            "benchmarks/results/black_scholes.csv",
            { result }
        );
    }

}