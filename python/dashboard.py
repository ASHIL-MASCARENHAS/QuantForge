import requests
import streamlit as st
from config import API_URL

st.set_page_config(
    page_title="QuantForge",
    page_icon="📈",
    layout="wide",
)

st.title("📈 QuantForge")

st.markdown(
"""
### Modern C++23 Quantitative Finance Library

Analytical and numerical pricing of European options through a modular C++ engine,
exposed via Python bindings, FastAPI, and an interactive Streamlit dashboard.
"""
)

st.divider()

with st.sidebar:

    st.title("📈 QuantForge")

    st.markdown(
        """
        **Modern C++23 Quantitative Finance Library**

        ---
        ### Stack

        - Modern C++23
        - pybind11
        - FastAPI
        - Streamlit

        ---
        ### Models

        - Black–Scholes
        - Binomial Tree

        ---
        ### APIs

        ✔ REST API

        ✔ Python Bindings

        ✔ Benchmark Framework
        """
    )

st.subheader("Market Parameters")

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

if st.button("🚀 Price Option", width="stretch"):

    try:

        price = requests.post(
            f"{API_URL}/price",
            json=payload,
            timeout=5,
        )

        price.raise_for_status()

        greeks = requests.post(
            f"{API_URL}/greeks",
            json=payload,
            timeout=5,
        )

        greeks.raise_for_status()

        price = price.json()
        greeks = greeks.json()

    except requests.exceptions.ConnectionError:

        st.error(
            "❌ Unable to connect to the QuantForge API.\n\n"
            "Please make sure the FastAPI server is running."
        )

        st.stop()

    except requests.exceptions.Timeout:

        st.error(
            "⌛ The request timed out."
        )

        st.stop()

    except requests.exceptions.HTTPError as e:

        st.error(
            f"HTTP Error: {e}"
        )

        st.stop()

    except Exception as e:

        st.error(
            f"Unexpected error:\n{e}"
        )

        st.stop()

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

    st.success("Pricing completed successfully.")

    st.divider()

    g1, g2, g3, g4 = st.columns(4)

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

    g4.metric(
        "Rho",
        f"{greeks['rho']:.6f}"
    )

st.divider()

st.caption(
    "QuantForge • Modern C++23 • FastAPI • pybind11 • Streamlit"
)