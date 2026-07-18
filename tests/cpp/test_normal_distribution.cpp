#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <quant/math/normal_distribution.hpp>

using namespace quantforge::math;

TEST_CASE("Normal CDF at zero")
{
    REQUIRE(normal_cdf(0.0) == Catch::Approx(0.5));
}

TEST_CASE("Normal PDF at zero")
{
    REQUIRE(
        normal_pdf(0.0)
        ==
        Catch::Approx(0.3989422804014327)
    );
}

TEST_CASE("CDF symmetry")
{
    REQUIRE(
        normal_cdf(-1.25)
        ==
        Catch::Approx(
            1.0 - normal_cdf(1.25)
        )
    );
}