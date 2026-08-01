import requests
import streamlit as st
from config import API_URL

st.set_page_config(
    page_title="QuantForge",
    page_icon="📈",
    layout="wide",
)

st.title("📈 QuantForge")
st.subheader("Modern C++23 Option Pricing Engine")

col1, col2 = st.columns(2)

with col1:

    spot = st.number_input(
        "Spot Price",
        value=100.0
    )

    strike = st.number_input(
        "Strike",
        value=100.0
    )

    volatility = st.number_input(
        "Volatility",
        value=0.20,
        step=0.01
    )

    maturity = st.number_input(
        "Maturity (Years)",
        value=1.0
    )

with col2:

    rate = st.number_input(
        "Risk-free Rate",
        value=0.05
    )

    dividend = st.number_input(
        "Dividend Yield",
        value=0.0
    )

    option_type = st.radio(
        "Option Type",
        ["Call", "Put"]
    )

payload = {
    "spot": spot,
    "strike": strike,
    "volatility": volatility,
    "rate": rate,
    "dividend": dividend,
    "maturity": maturity,
    "is_call": option_type == "Call"
}

if st.button("Calculate"):

    price = requests.post(
        f"{API_URL}/price",
        json=payload,
        timeout=5,
    ).json()


    greeks = requests.post(
        f"{API_URL}/greeks",
        json=payload,
        timeout=5,
    ).json()

    st.success("Pricing Complete")

    c1, c2 = st.columns(2)

    with c1:

        st.metric(
            "Option Price",
            f"{price['price']:.6f}"
        )

    with c2:

        st.metric(
            "Delta",
            f"{greeks['delta']:.6f}"
        )

    st.divider()

    g1, g2, g3 = st.columns(3)

    g1.metric(
        "Gamma",
        f"{greeks['gamma']:.6f}"
    )

    g2.metric(
        "Theta",
        f"{greeks['theta']:.6f}"
    )

    g3.metric(
        "Vega",
        f"{greeks['vega']:.6f}"
    )

    st.metric(
        "Rho",
        f"{greeks['rho']:.6f}"
    )