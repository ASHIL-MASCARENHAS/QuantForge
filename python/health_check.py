import importlib

packages = [
    "numpy",
    "pandas",
    "pyarrow",
    "streamlit",
    "fastapi",
    "uvicorn",
    "quantforge",
]

print("=" * 50)
print("QuantForge Environment Check")
print("=" * 50)

failed = False

for package in packages:
    try:
        module = importlib.import_module(package)
        version = getattr(module, "__version__", "N/A")
        print(f"[OK] {package:<12} {version}")
    except Exception as e:
        failed = True
        print(f"[FAIL] {package:<12} {e}")

print("=" * 50)

if failed:
    print("Environment NOT ready.")
else:
    print("Environment READY.")