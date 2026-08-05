<p align="center">
  <img src="assets/banner.png" alt="QuantForge Banner" width="100%">
</p>

# QuantForge

> A Modern C++23 Quantitative Finance Library for Derivatives Pricing, Risk Analytics, and Numerical Methods.

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)]()
[![Python](https://img.shields.io/badge/Python-3.11+-green.svg)]()
[![CMake](https://img.shields.io/badge/CMake-3.25+-orange.svg)]()
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)]()

---

Modern quantitative finance requires software that is mathematically rigorous, computationally efficient, and architecturally maintainable.

QuantForge is an open-source quantitative finance library that combines a Modern C++23 pricing engine with Python bindings, REST APIs, benchmarking tools, and an interactive Streamlit dashboard.

## Project Overview

QuantForge was designed to demonstrate how modern quantitative finance software is engineered using modular C++ rather than monolithic scripts.

The project separates mathematical models, financial instruments, market data, numerical methods, APIs, and user interfaces into independent components while exposing a consistent pricing interface across the entire system.

The current release focuses on pricing European vanilla options using both analytical and numerical methods while providing benchmark tooling and interactive visualisation.

Rather than serving as a trading system, QuantForge is intended as an educational and engineering-focused library demonstrating professional software architecture for quantitative finance.

## Why QuantForge?

Many educational implementations of option pricing consist of a single source file containing mathematical formulas.

Real-world quantitative libraries are structured differently.

QuantForge emphasizes:

- modular software architecture
- reusable pricing interfaces
- separation of mathematical models from infrastructure
- benchmark-driven development
- automated testing
- Python interoperability
- REST services
- interactive dashboards

This approach allows new pricing models to be added without modifying existing infrastructure while keeping the codebase maintainable and extensible.

## Features

### Pricing Models

- Black–Scholes analytical pricer
- Cox–Ross–Rubinstein Binomial Tree pricer
- American option support (Binomial Tree)

### Risk Analytics

- Analytical Greeks
- Finite Difference Greeks
- Implied Volatility Solver

### Engineering

- Modern C++23
- pybind11 Python bindings
- FastAPI REST API
- Streamlit dashboard
- Benchmark framework
- CSV export
- Catch2 unit tests
- GitHub Actions CI

### Numerical Analysis

- Runtime benchmarking
- Convergence studies
- Error analysis

## Project Status

Current Release

**v0.1.0**

### Completed

- Black–Scholes pricing
- Binomial Tree pricing
- Greeks
- Benchmark framework
- Python bindings
- FastAPI
- Streamlit dashboard
- Continuous Integration

### Planned (v0.2.0)

- Cross-platform packaging
- Linux build support
- Monte Carlo pricing
- Cloud deployment
- Docker support

## Architecture

<p align="center">
  <img src="assets/architecture.svg" width="850">
</p>

QuantForge follows a layered architecture that separates financial models, numerical methods, APIs, and user interfaces into independent modules.

```text
                    Streamlit Dashboard
                           │
                           ▼
                     FastAPI REST API
                           │
                           ▼
                  Python Bindings (pybind11)
                           │
                           ▼
               Modern C++23 Pricing Engine
        ┌──────────────────┼──────────────────┐
        │                  │                  │
        ▼                  ▼                  ▼
 Black–Scholes      Binomial Tree      Greeks Engine
        │                  │                  │
        └──────────────────┼──────────────────┘
                           ▼
               Financial Instruments & Market Data
```

This separation allows the pricing engine to remain completely independent from the user interface, making it reusable across command-line applications, Python scripts, REST services, and future graphical frontends.

The project follows a modular design where each component has a single responsibility, making the codebase easier to test, maintain, and extend.

## Repository Structure

```text
QuantForge/
│
├── benchmarks/          # Performance benchmarks and convergence studies
├── cpp/
│   ├── include/
│   │   └── quant/
│   │       ├── benchmark/
│   │       ├── greeks/
│   │       ├── instruments/
│   │       ├── models/
│   │       ├── pricers/
│   │       └── utils/
│   └── src/
│
├── python/
│   ├── api.py
│   ├── app.py
│   ├── dashboard.py
│   ├── engine.py
│   ├── schemas.py
│   └── pages/
│
├── tests/
│
├── CMakeLists.txt
├── README.md
└── requirements.txt
```

## Pricing Models

### Black–Scholes Analytical Model

Implements the closed-form solution for pricing European call and put options under the assumptions of constant volatility, continuous trading, and lognormally distributed asset prices.

Features:

- European Calls
- European Puts
- Analytical Greeks
- Continuous dividend yield

---

### Cox–Ross–Rubinstein Binomial Tree

Implements a recombining lattice for pricing options through backward induction.

Features:

- European options
- American options
- Early exercise
- Adjustable tree depth

The benchmark framework compares convergence against the analytical Black–Scholes solution as the number of tree steps increases.

---

### Greeks

Risk sensitivities are available through both analytical formulas and finite-difference approximations.

Implemented Greeks:

- Delta
- Gamma
- Theta
- Vega
- Rho

The dual implementation enables validation of analytical results against numerical approximations.

## Benchmark Framework

### Benchmark Explorer

<p align="center">
  <img src="assets/benchmark.png" width="900">
</p>

QuantForge includes a lightweight benchmarking framework for evaluating pricing algorithms.

Current benchmarks include:

- Runtime measurements
- Median execution time
- Minimum execution time
- Maximum execution time
- Convergence studies
- CSV export

The convergence benchmark compares Binomial Tree prices against the analytical Black–Scholes solution across increasing tree depths.

This provides insight into the trade-off between computational cost and numerical accuracy.

## Performance Snapshot

Example benchmark results (Windows, Release build)

| Model | Average Runtime |
|-------|----------------:|
| Black–Scholes | ~0.2–0.6 μs |
| Binomial Tree (1000 steps) | ~4–5 ms |

Binomial Tree convergence demonstrates decreasing pricing error as the number of tree steps increases while computational cost increases accordingly.

## Python API

The C++ pricing engine is exposed to Python using **pybind11**, allowing pricing models to be used directly from Python while retaining native C++ performance.

### Example

```python
import quantforge

pricer = quantforge.BlackScholesPricer()

price = pricer.price(
    spot=100,
    strike=100,
    volatility=0.20,
    rate=0.05,
    dividend=0.00,
    maturity=1.0,
    is_call=True,
)

print(price.price)
```

The same C++ implementation powers the Python API, REST API, and Streamlit dashboard, ensuring consistent numerical results across all interfaces.

## REST API

### Swagger UI

<p align="center">
  <img src="assets/swagger.png" width="900">
</p>

QuantForge exposes its pricing engine through a FastAPI backend.

### Health Check

```http
GET /health
```

Response

```json
{
    "status": "ok",
    "service": "QuantForge",
    "version": "1.0.0"
}
```

---

### Price an Option

```http
POST /price
```

Request

```json
{
    "spot":100,
    "strike":100,
    "volatility":0.20,
    "rate":0.05,
    "dividend":0.00,
    "maturity":1.0,
    "is_call":true
}
```

Response

```json
{
    "price":10.450584
}
```

---

### Greeks

```http
POST /greeks
```

Response

```json
{
    "delta":0.636831,
    "gamma":0.018762,
    "theta":-6.414028,
    "vega":37.524035,
    "rho":53.232482
}
```

Interactive API documentation is available through FastAPI's Swagger UI.

## Streamlit Dashboard

### Dashboard

<p align="center">
  <img src="assets/dashboard.png" width="900">
</p>

The project includes an interactive dashboard built with Streamlit.

Current functionality includes:

- Option pricing
- Greeks computation
- Benchmark explorer
- Runtime visualization
- Convergence analysis
- CSV export

The dashboard communicates with the FastAPI backend while all pricing calculations are executed by the underlying Modern C++23 engine.

### Benchmark Explorer

<p align="center">
  <img src="assets/benchmark.png" width="900">
</p>

## Building from Source

### Clone

```bash
git clone https://github.com/<username>/QuantForge.git

cd QuantForge
```

---

### Configure

```bash
cmake --preset windows-msvc
```

---

### Build

```bash
cmake --build --preset debug
```

---

### Run Tests

```bash
ctest --test-dir out/build/windows-msvc
```

---

### Launch FastAPI

```bash
uvicorn python.app:app --reload
```

---

### Launch Dashboard

```bash
streamlit run python/dashboard.py
```

## Testing

QuantForge uses Catch2 for automated unit testing.

Current test coverage includes:

- Black–Scholes mathematics
- Pricing validation
- Put–call parity
- Greeks
- Root finding
- Implied volatility
- American options
- Binomial Tree behaviour

All tests are executed automatically through GitHub Actions for every push and pull request.

## Roadmap

### v0.1.0

- Black–Scholes pricing
- Binomial Tree pricing
- American options
- Analytical Greeks
- Finite Difference Greeks
- Implied Volatility Solver
- Benchmark framework
- Python bindings
- FastAPI
- Streamlit dashboard

---

### v0.2.0 (Planned)

- Cross-platform build support
- Linux packaging
- Monte Carlo pricing
- Variance reduction techniques
- Cloud deployment
- Improved packaging workflow

---

### Future

- Finite Difference PDE solvers
- Local volatility models
- Yield curve modelling
- Exotic options
- Portfolio risk analytics

## Acknowledgements

QuantForge draws inspiration from classical quantitative finance literature and modern C++ software engineering practices.

Key references include:

- Fischer Black & Myron Scholes
- John C. Cox, Stephen Ross & Mark Rubinstein
- Dan Stefanica — *A Primer for the Mathematics of Financial Engineering*
- Aaron De La Rosa — *Mastering Quantitative Finance with Modern C++*

---

## License

This project is released under the MIT License.

## Disclaimer

QuantForge is an educational and engineering-focused quantitative finance project.

It is intended to demonstrate numerical methods, software architecture, and modern C++ development practices. It should not be interpreted as investment advice or a production trading system.