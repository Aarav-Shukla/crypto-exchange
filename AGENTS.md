# Project contract

Build an educational exchange with simulated assets only. Never connect to
mainnet or use real funds. Prioritize a complete exchange over the chain.
Day 1 is setup only. Wait for explicit user approval before implementing
the matching engine. See docs/architecture.md, docs/roadmap.md and docs/tasks.md.

## Working agreement

- Inspect current changes and preserve user work. Use small feature branches.
  Explain the plan and affected files before editing. Implement with tests,
  run relevant checks, report results and gaps, suggest a commit message.
  No automatic push, merge or destructive Git operations without approval.
- Teach the trade-offs in plain language. Document invariants, complexity,
  debt and unfinished work. Never invent measurements or claim untested success.
- Use C++20, CMake, explicit std:: qualification and braces around all branches
  and loops. Keep code readable for a CS student. Use GoogleTest for native
  behavior and pytest for API and integration tests. Never hardcode test answers.
- Use pybind11, FastAPI, PostgreSQL and WebSockets in one backend. Use Next.js,
  TypeScript, Tailwind and shadcn/ui for a responsive dark terminal.
  Prefer simple modules. Justify dependencies. Avoid Redis, Kafka, Kubernetes
  and extra services unless a measured need warrants them.
- Use checked fixed-point integers, deterministic sequencing, price-time FIFO,
  balance reservation and balanced postings per asset. Test replay and races.
- Implement protocol logic in C++ with library cryptography (OpenSSL).
  Never implement cryptographic primitives. Never log or commit secrets or
  private keys. Configure via environment and maintain .env.example.
- Keep Docker Compose and GitHub Actions current. No paid services without approval.
  See README.md for build commands.
