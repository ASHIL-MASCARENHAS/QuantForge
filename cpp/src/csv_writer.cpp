#include <quant/benchmark/csv_writer.hpp>

#include <fstream>

namespace quantforge
{

    void CsvWriter::write(
        const std::string& filename,
        const std::vector<BenchmarkResult>& results
    ) const
    {
        std::ofstream file(filename);

        file
            << "Model,"
            << "Iterations,"
            << "Average(us),"
            << "Median(us),"
            << "Standard Deviation(us),"
            << "Minimum(us),"
            << "Maximum(us),"
            << "Value,"
            << "Reference,"
            << "Absolute Error\n";

        for (const auto& r : results)
        {
            file
                << r.name << ','
                << r.iterations << ','
                << r.average_microseconds << ','
				<< r.median_microseconds << ','
                << r.minimum_microseconds << ','
                << r.maximum_microseconds << ','
                << r.value << ','
                << r.reference << ','
                << r.absolute_error
                << '\n';
        }
    }

}