import json
from pathlib import Path

import requests

BASE_URL = "http://127.0.0.1:8787"
DATA_DIR = Path(__file__).parent / "data"


def load_json(name):
    with open(DATA_DIR / name) as f:
        return json.load(f)


def check_health():
    response = requests.get(f"{BASE_URL}/v1/health", timeout=5)
    response.raise_for_status()
    return response.json()


def main():
    print(check_health())


if __name__ == "__main__":
    main()
