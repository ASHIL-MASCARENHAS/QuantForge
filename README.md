# QuantForge
A high-performance derivatives pricing and risk analytics engine built with modern C++23, with Python interoperability through pybind11 and deployment through FastAPI.

> **Status:** Under active development.

## Overview
QuantForge is a quantitative finance engineering project focused on the design and implementation of numerical methods for derivatives pricing and risk analysis. The core pricing infrastructure is implemented in modern C++23, while Python is used as an interoperability and application layer for API access and interactive analytics.

The project is designed to explore the intersection of:
* Quantitative finance
* Financial mathematics
* Numerical methods
* Modern C++
* Performance engineering
* Python/C++ interoperability

## Planned Architecture
```text
Streamlit Dashboard
        |
        | HTTP / JSON
        v
 FastAPI Service
        |
        | pybind11
        v
C++23 QuantForge Engine
        +-- Instruments
        +-- Pricing Models
        +-- Pricing Engines
        +-- Greeks & Risk
        +-- Numerical Methods
        +-- Calibration
```

### Planned Pricing Methods
* Black-Scholes-Merton analytical pricing
* Cox-Ross-Rubinstein binomial trees
* Monte Carlo simulation
* Variance reduction techniques
* Finite-difference methods
* Crank-Nicolson pricing

### Planned Risk Analytics
* Delta
* Gamma
* Vega
* Theta
* Rho
* Implied volatility

## Technology Stack

* **Core Engine:** C++23, CMake
* **Python Interoperability:** pybind11
* **API:** FastAPI
* **Interactive Analytics:** Streamlit
* **Testing:** CTest (C++ unit testing framework), pytest

## Project Structure
```text
QuantForge/
├── cpp/
│   ├── include/
│   │   └── quant/
│   │       ├── instruments/
│   │       ├── models/
│   │       ├── pricers/
│   │       ├── math/
│   │       └── risk/
│   └── src/
├── bindings/
├── python/
│   ├── api/
│   └── dashboard/
├── tests/
│   ├── cpp/
│   └── python/
├── benchmarks/
└── docs/
```

## Development Roadmap
The project is being developed incrementally, beginning with analytical European option pricing and progressing toward numerical pricing methods, risk analytics, Python interoperability, benchmarking, and deployment.

## References
The mathematical and implementation foundations of this project are primarily informed by:
* Aaron De la Rosa, *Mastering Quantitative Finance with Modern C++23*
* Dan Stefanica, *A Primer for the Mathematics of Financial Engineering*

## Disclaimer

This project is intended for educational, research, and portfolio purposes. It is not intended to provide financial or investment advice.
