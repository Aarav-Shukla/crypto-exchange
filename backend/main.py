from fastapi import FastAPI

app = FastAPI(title="Exchange sandbox")


@app.get("/health")
def health() -> dict[str, str]:
    """Process liveness only. No storage or matching checks yet."""
    return {"status": "ok"}
