#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/math/root_finding.hpp>   // root_finding.cpp
// or the appropriate quant headers for test_greeks.cpp

#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>                         // only for root_finding.cpp


TEST_CASE("Bisection computes sqrt(2)")
{
    using namespace quantforge::math;

    auto result =
        bisection(
            [](double x)
            {
                return x * x - 2.0;
            },
            0.0,
            2.0);

    REQUIRE(result.converged());

    REQUIRE(result.root ==
        Catch::Approx(std::sqrt(2.0))
        .epsilon(1e-10));
}

TEST_CASE("Bisection detects invalid bracket")
{
    using namespace quantforge::math;

    auto result =
        bisection(
            [](double x)
            {
                return x * x + 1.0;
            },
            -1.0,
            1.0);

    REQUIRE(result.status ==
        RootStatus::InvalidBracket);
}

TEST_CASE("Bisection converges in finite iterations")
{
    using namespace quantforge::math;

    auto result =
        bisection(
            [](double x)
            {
                return x * x - 9.0;
            },
            0.0,
            5.0);

    REQUIRE(result.iterations > 0);
}

TEST_CASE("Newton computes sqrt(2)")
{
    using namespace quantforge::math;

    auto result =
        newton_raphson(
            [](double x)
            {
                return x * x - 2.0;
            },
            [](double x)
            {
                return 2.0 * x;
            },
            1.0);

    REQUIRE(result.converged());

    REQUIRE(result.root ==
        Catch::Approx(std::sqrt(2.0))
        .epsilon(1e-10));
}

TEST_CASE("Newton detects zero derivative")
{
    using namespace quantforge::math;

    auto result =
        newton_raphson(
            [](double x)
            {
                return x * x;
            },
            [](double x)
            {
                return 2.0 * x;
            },
            0.0);

    REQUIRE(result.status ==
        RootStatus::ZeroDerivative);
}