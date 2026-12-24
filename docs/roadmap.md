# Fourteen-day target

Day 1 ends with a review. Wait for approval before day 2.
Use the issue IDs in [tasks](tasks.md) to track progress.

| Day | Milestone | Exit check |
| --- | --- | --- |
| 1 | Bootstrap the repository | Build native and web targets |
| 2 | Implement the order book | GoogleTest covers best quotes, FIFO ties, duplicate IDs and middle cancellation |
| 3 | Match orders deterministically | Test maker pricing, partial fills, sweeps, expired remainders, concurrent submissions and identical replay. |
| 4 | Reserve funds and journal changes | Reject insufficient funds and overflow |
| 5 | Expose the exchange API | pytest covers account isolation, validation, placement, cancellation, duplicate requests, portfolio, history and recovery. |
| 6 | Stream committed events | Reconnecting clients rebuild from snapshots |
| 7 | Build the trading terminal | Place and cancel orders |
| 8 | Define block encoding and hashing | Test canonical bytes, SHA-256 vectors, odd leaf counts and tamper detection. |
| 9 | Validate signed UTXO transfers | Reject invalid signatures, missing inputs, overspends, repeated inputs and conflicting pending spends. |
| 10 | Mine and validate blocks | Reject invalid targets, roots and double spends |
| 11 | Synchronize three nodes | Three Compose nodes with independent volumes converge after late join, partition and restart |
| 12 | Connect simulated settlement | Test confirmation boundary, duplicate scans, crash retries and reorg freezes |
| 13 | Measure and test end to end | Publish scripts, environment and raw samples for orders/s, latency percentiles and RSS |
| 14 | Prepare a reproducible demo | Rehearse from clean checkout, document limitations and link measured results |

At day 7, require a restart-safe place, fill, cancel and reconcile demo.
If that fails, use days 8–12 to fix exchange correctness before starting chain work.
Keep days 13–14 for tests and demonstration. Defer the chain and explorer
together if necessary. Never show simulated settlement as live functionality.
