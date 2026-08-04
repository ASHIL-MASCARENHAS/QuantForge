from pathlib import Path

import pandas as pd
import streamlit as st

st.set_page_config(page_title="Benchmark Explorer")

st.title("📈 Benchmark Explorer")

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
    "Tree Steps",
    int(latest["Steps"])
)

col2.metric(
    "Runtime (µs)",
    f"{latest['Average(us)']:.2f}"
)

error_column = (
    "AbsoluteError"
    if "AbsoluteError" in df.columns
    else "Absolute Error"
)

col3.metric(
    "Absolute Error",
    f"{latest[error_column]:.6f}"
)

# ---------- Table ----------

st.subheader("Benchmark Data")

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

st.subheader("⚡ Runtime vs Binomial Tree Steps")

runtime = (
    df
    .set_index("Steps")
    ["Average(us)"]
)

st.line_chart(runtime)

# ---------- Error ----------

st.subheader("📉 Convergence to Black–Scholes")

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