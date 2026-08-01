from fastapi import APIRouter

from .schemas import (
    PriceRequest,
    PriceResponse,
    GreeksResponse,
)

from .engine import pricer


router = APIRouter()

@router.post("/price", response_model=PriceResponse)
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

@router.post("/greeks", response_model=GreeksResponse)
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

@router.get("/health")
def health():
    return {
        "status": "ok",
        "service": "QuantForge",
        "version": "1.0.0",
    }

@router.get("/")
def root():
    return {
        "message": "QuantForge API",
        "docs": "/docs",
    }

@router.get("/version")
def version():
    return {
        "version": "1.0.0",
        "engine": "QuantForge",
    }