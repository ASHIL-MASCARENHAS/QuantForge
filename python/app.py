from pathlib import Path
import sys

build_dir = (
    Path(__file__).resolve().parent.parent
    / "out"
    / "build"
    / "windows-msvc"
    / "Debug"
)

sys.path.insert(0, str(build_dir))

import quantforge

from fastapi import FastAPI
from .schemas import (
    PriceRequest,
    PriceResponse,
    GreeksResponse,
)

app = FastAPI(
    title="QuantForge",
    version="1.0.0",
)

pricer = quantforge.BlackScholesPricer()

@app.post("/price", response_model=PriceResponse)
def price(req: PriceRequest):

    result = pricer.price(
        spot=req.spot,
        strike=req.strike,
        volatility=req.volatility,
        rate=req.rate,
        dividend=req.dividend,
        maturity=req.maturity,
        is_call=req.is_call,
    )

    return PriceResponse(
        price=result.price
    )

@app.post("/greeks", response_model=GreeksResponse)
def greeks(req: PriceRequest):

    g = pricer.greeks(
        spot=req.spot,
        strike=req.strike,
        volatility=req.volatility,
        rate=req.rate,
        dividend=req.dividend,
        maturity=req.maturity,
        is_call=req.is_call,
    )

    return GreeksResponse(
        delta=g.delta,
        gamma=g.gamma,
        theta=g.theta,
        vega=g.vega,
        rho=g.rho,
    )

