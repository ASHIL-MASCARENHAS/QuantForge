import requests
from config import API_URL

response = requests.get(f"{API_URL}/health")

assert response.status_code == 200

print(response.json())