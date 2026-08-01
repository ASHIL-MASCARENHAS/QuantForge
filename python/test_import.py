import sys
from pathlib import Path

build_dir = (
    Path(__file__).resolve().parent.parent
    / "out"
    / "build"
    / "windows-msvc"
    / "Debug"
)

sys.path.insert(0, str(build_dir))

import quantforge

pricer = quantforge.BlackScholesPricer()

result = pricer.price(
    spot=100.0,
    strike=100.0,
    volatility=0.20,
    rate=0.05,
    maturity=1.0,
)

print("Price:", result.price)

greeks = pricer.greeks(
    spot=100.0,
    strike=100.0,
    volatility=0.20,
    rate=0.05,
    maturity=1.0,
)

print("Delta :", greeks.delta)
print("Gamma :", greeks.gamma)
print("Theta :", greeks.theta)
print("Vega  :", greeks.vega)
print("Rho   :", greeks.rho)