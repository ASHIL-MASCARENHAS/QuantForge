from pydantic import BaseModel


class PriceRequest(BaseModel):
    spot: float
    strike: float
    volatility: float
    rate: float
    dividend: float = 0.0
    maturity: float
    is_call: bool = True


class PriceResponse(BaseModel):
    price: float


class GreeksResponse(BaseModel):
    delta: float
    gamma: float
    theta: float
    vega: float
    rho: float