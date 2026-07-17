#include <iostream>
#include <numbers>
#include <string_view>

int main()
{
    constexpr std::string_view engine_name{
        "QuantForge"
    };

    constexpr double pi{
        std::numbers::pi
    };

    std::cout
        << engine_name
        << " C++23 Quant Engine\n";

    std::cout
        << "C++23 environment initialized successfully.\n";

    std::cout
        << "pi = "
        << pi
        << '\n';

    return 0;
}