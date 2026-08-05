from pathlib import Path

import pandas as pd
import streamlit as st

st.set_page_config(page_title="Benchmark Explorer")

st.title("📈 Benchmark Explorer")

st.markdown(
"""
Explore the runtime and convergence behaviour of the
pricing engines implemented in QuantForge.

The benchmark compares the Binomial Tree model against
the analytical Black–Scholes solution.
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


csv_path = (
    Path(__file__).resolve().parents[2]
    / "benchmarks"
    / "results"
    / "convergence.csv"
)

df = pd.read_csv(csv_path)

# ---------- Clean data ----------

df["Steps"] = (
    df["Model"]
    .str.extract(r"\((\d+)\)")
    .astype(int)
)

df = df.sort_values("Steps")

# ---------- KPI Cards ----------

latest = df.iloc[-1]

col1, col2, col3 = st.columns(3)

col1.metric(
    "Maximum Tree Depth",
    int(latest["Steps"])
)

col2.metric(
    "Average Runtime (µs)",
    f"{latest['Average(us)']:.2f}"
)

error_column = (
    "Pricing Error"
    if "AbsoluteError" in df.columns
    else "Absolute Error"
)

col3.metric(
    "Pricing Error",
    f"{latest[error_column]:.6f}"
)

# ---------- Table ----------

st.subheader("Convergence Results")
st.info(
"""
Reference Model:
Black–Scholes

Benchmark Model:
Binomial Tree
"""
)

display = df[
    [
        "Steps",
        "Average(us)",
        "Value",
        "Reference",
        error_column,
    ]
]

st.dataframe(display, use_container_width=True)

csv = df.to_csv(index=False)

st.download_button(
    "📥 Download CSV",
    csv,
    file_name="convergence.csv",
    mime="text/csv",
)

# ---------- Runtime ----------

st.subheader("⚡ Runtime Scaling")

runtime = (
    df
    .set_index("Steps")
    ["Average(us)"]
)

st.line_chart(runtime)

# ---------- Error ----------

st.subheader("📉 Pricing Error Convergence")

error_column = (
    "AbsoluteError"
    if "AbsoluteError" in df.columns
    else "Absolute Error"
)

error = (
    df
    .set_index("Steps")
    [error_column]
)

st.line_chart(error)

st.divider()

st.markdown(
"""
### Interpretation

- Runtime increases with the number of tree steps.
- Pricing error decreases as the tree converges to the analytical Black–Scholes solution.
- The benchmark illustrates the trade-off between computational cost and numerical accuracy.
"""
)