import os

API_URL = os.getenv(
    "QUANTFORGE_API_URL",
    "http://127.0.0.1:8000",
).rstrip("/")