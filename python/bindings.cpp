#include <pybind11/pybind11.h>

#include <quant/pricers/black_scholes_pricer.hpp>
#include <quant/pricers/pricing_result.hpp>
#include <quant/greeks/greeks.hpp>

#include <quant/instruments/european_option.hpp>
#include <quant/instruments/option_type.hpp>
#include <quant/models/market_data.hpp>

namespace py = pybind11;

using namespace quantforge;

PYBIND11_MODULE(quantforge, m)
{
    m.doc() = "QuantForge Python bindings";

    py::class_<PricingResult>(m, "PricingResult")
        .def_readonly("price", &PricingResult::price);

    py::class_<greeks::Greeks>(m, "Greeks")
        .def_readonly("delta", &greeks::Greeks::delta)
        .def_readonly("gamma", &greeks::Greeks::gamma)
        .def_readonly("theta", &greeks::Greeks::theta)
        .def_readonly("vega", &greeks::Greeks::vega)
        .def_readonly("rho", &greeks::Greeks::rho);

    py::class_<BlackScholesPricer>(m, "BlackScholesPricer")
        .def(py::init<>())
        .def(
            "price",
            [](
                const BlackScholesPricer& self,
                double spot,
                double strike,
                double volatility,
                double rate,
                double dividend,
                double maturity,
                bool is_call
                )
            {
                EuropeanOption option{
                    is_call ? OptionType::Call
                            : OptionType::Put,
                    strike,
                    maturity
                };

                MarketData market{
                    spot,
                    volatility,
                    rate,
                    dividend
                };

                return self.price(
                    option,
                    market
                );
            },
            py::arg("spot"),
            py::arg("strike"),
            py::arg("volatility"),
            py::arg("rate"),
            py::arg("dividend") = 0.0,
            py::arg("maturity"),
            py::arg("is_call") = true
        )
        .def(
            "greeks",
            [](
                const BlackScholesPricer&,
                double spot,
                double strike,
                double volatility,
                double rate,
                double dividend,
                double maturity,
                bool is_call
                )
            {
                EuropeanOption option{
                    is_call
                        ? OptionType::Call
                        : OptionType::Put,
                    strike,
                    maturity
                };

                MarketData market{
                    spot,
                    volatility,
                    rate,
                    dividend
                };

                return quantforge::greeks::calculate(
                    option,
                    market
                );
            },
            py::arg("spot"),
            py::arg("strike"),
            py::arg("volatility"),
            py::arg("rate"),
            py::arg("dividend") = 0.0,
            py::arg("maturity"),
            py::arg("is_call") = true
        );
}