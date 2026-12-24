# crypto-exchange

An educational exchange with a planned custom blockchain settlement layer.
Simulated currency only. No real funds or mainnet connections.

**Day 1** includes a C++20 build check, a version-only pybind11 module,
a FastAPI liveness route, a Next.js landing page and local PostgreSQL configuration.
Trading, accounts, persistence and chain nodes are pending. No performance claims yet.

[Architecture](docs/architecture.md) · [Roadmap](docs/roadmap.md) · [Issues](docs/tasks.md) · [Contributing](AGENTS.md)

## Local setup on Windows

Use PowerShell from this directory with Python 3.12–3.14 (including development
headers), a C++20 compiler such as GCC 13 on PATH, Node 24 and npm.
Docker Desktop with Linux containers is needed only for the database.

```powershell
python -m venv .venv
$env:Path = "$(Get-Location)\.venv\Scripts;$env:Path"
python -m pip install --upgrade pip
python -m pip install cmake ninja -r tests/requirements.txt
cmake -S . -B build -G Ninja -DBUILD_BINDINGS=ON "-Dpybind11_DIR=$(python -m pybind11 --cmakedir)"
cmake --build build
ctest --test-dir build --output-on-failure
python -m pytest -q tests
npm.cmd --prefix frontend ci
npm.cmd --prefix frontend run build
```

The PATH change lasts for this shell. Without bindings, omit both -D flags
in a new build directory. Linux commands are in [.github/workflows/ci.yml](.github/workflows/ci.yml).

## Run locally

Use separate terminals from the repository root.

```powershell
.\.venv\Scripts\python.exe -m uvicorn backend.main:app --reload
```

Visit [health](http://127.0.0.1:8000/health) or [API docs](http://127.0.0.1:8000/docs).
Liveness does not check PostgreSQL.

```powershell
npm.cmd --prefix frontend run dev
```

Open the [sandbox](http://localhost:3000). The placeholder has no API dependency.

## Optional database

Copy .env.example to .env if absent. Set POSTGRES_PASSWORD to a unique local
password. Keep .env private. Run these commands with Docker Desktop running.

```powershell
docker compose config --quiet
docker compose up -d --wait
docker compose exec -T db psql -U exchange -d exchange -c 'SELECT 1'
docker compose down
```

The named volume survives shutdown. No application tables exist yet.
GoogleTest, shadcn/ui and OpenSSL will be added with their first consumers.
Python requirements currently use version ranges. Lock them before deployment.
