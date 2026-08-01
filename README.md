# QuantForge

> A modern **C++23 quantitative finance library** featuring analytical and numerical option pricing models, Python bindings via **pybind11**, a **FastAPI** REST service, and an interactive **Streamlit** dashboard.

---

## Overview

QuantForge is an educational and engineering-focused quantitative finance library designed to demonstrate modern software architecture alongside numerical methods used in derivatives pricing.

The project combines:

- Modern C++23
- Object-oriented design
- Financial engineering
- Numerical methods
- Python interoperability
- REST APIs
- Interactive visualization
- Automated testing and continuous integration

Rather than being a collection of pricing formulas, QuantForge is structured as a modular pricing engine that can grow into a larger quantitative research and risk analytics framework.

---

## Features

### Pricing Models

- Black–Scholes analytical pricing
- Cox–Ross–Rubinstein Binomial Tree

### Risk Analytics

- Analytical Greeks
- Finite Difference Greeks validation
- Implied Volatility Solver

### Engineering

- Modern C++23
- CMake build system
- Catch2 unit testing
- GitHub Actions CI

### Python

- pybind11 bindings
- FastAPI REST API
- Streamlit dashboard

---

## Architecture

```mermaid
flowchart TD

A[Streamlit Dashboard]

A --> B[FastAPI REST API]

B --> C[pybind11]

C --> D[QuantForge Core]

D --> E[Black-Scholes]

D --> F[Binomial Tree]

D --> G[Greeks]

D --> H[Implied Volatility]
```

---

## Technology Stack

| Layer | Technology |
|--------|------------|
| Core Library | C++23 |
| Build System | CMake |
| Testing | Catch2 |
| Python Bindings | pybind11 |
| Backend | FastAPI |
| Frontend | Streamlit |
| Continuous Integration | GitHub Actions |

---

## Current Project Status

### Completed

- Modern C++ pricing engine
- Black–Scholes model
- Binomial Tree model
- Greeks
- Implied Volatility Solver
- Python bindings
- REST API
- Streamlit dashboard
- Automated CI
- Comprehensive unit tests

### In Progress

- Professional documentation
- Benchmarks
- Cross-platform builds
- Docker deployment

### Planned

- Monte Carlo pricing
- Asian options
- Barrier options
- Local volatility models
- Heston model
- Calibration framework

---

## References
The mathematical and implementation foundations of this project are primarily informed by:
* Aaron De la Rosa, *Mastering Quantitative Finance with Modern C++23*
* Dan Stefanica, *A Primer for the Mathematics of Financial Engineering*

## Disclaimer

This project is intended for educational, research, and portfolio purposes. It is not intended to provide financial or investment advice.
