#include <catch2/catch_test_macros.hpp>

#include <quant/pricers/black_scholes_pricer.hpp>

using namespace quantforge;

TEST_CASE("BlackScholesPricer can be constructed")
{
    BlackScholesPricer pricer;

    SUCCEED();
}