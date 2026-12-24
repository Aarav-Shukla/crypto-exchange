# Issue backlog

Each heading links to its GitHub issue. Check GitHub for current status.
P0 is required for the exchange demo. P1 is the planned chain extension.
Issues are proposals, not completion reports.

## [EX-01 Bootstrap the repository](https://github.com/Aarav-Shukla/crypto-exchange/issues/1)

**P0** · Depends on no other issue.

Set up toolchains, design contracts, CI and local PostgreSQL.

### Acceptance criteria

- [ ] Build native and web targets.
- [ ] Test module import and liveness.
- [ ] Validate Compose and record runtime gaps.

## [EX-02 Implement the order book](https://github.com/Aarav-Shukla/crypto-exchange/issues/2)

**P0** · Depends on EX-01.

Define fixed-point types, sides, levels and ID index in C++20.

### Acceptance criteria

- [ ] GoogleTest covers best quotes, FIFO ties, duplicate IDs and middle cancellation.
- [ ] Document complexity.

## [EX-03 Match orders deterministically](https://github.com/Aarav-Shukla/crypto-exchange/issues/3)

**P0** · Depends on EX-02.

Add sequenced submission, limit and market execution and trade records.

### Acceptance criteria

- [ ] Test maker pricing, partial fills, sweeps, expired remainders, concurrent submissions and identical replay.

## [EX-04 Reserve funds and journal changes](https://github.com/Aarav-Shukla/crypto-exchange/issues/4)

**P0** · Depends on EX-03.

Add PostgreSQL migrations, account balances and double-entry postings.

### Acceptance criteria

- [ ] Reject insufficient funds and overflow.
- [ ] Test price improvement, cancellations, balanced journals and rollback.

## [EX-05 Expose the exchange API](https://github.com/Aarav-Shukla/crypto-exchange/issues/5)

**P0** · Depends on EX-04.

Bind C++ with pybind11 and persist requests through FastAPI.

### Acceptance criteria

- [ ] pytest covers account isolation, validation, placement, cancellation, duplicate requests, portfolio, history and recovery.

## [EX-06 Stream committed events](https://github.com/Aarav-Shukla/crypto-exchange/issues/6)

**P0** · Depends on EX-05.

Add public book and trade streams and private account updates.

### Acceptance criteria

- [ ] Reconnecting clients rebuild from snapshots.
- [ ] Test missing sequences, slow readers and private event isolation.

## [EX-07 Build the trading terminal](https://github.com/Aarav-Shukla/crypto-exchange/issues/7)

**P0** · Depends on EX-06.

Create responsive Next.js views with Tailwind and shadcn/ui.

### Acceptance criteria

- [ ] Place and cancel orders.
- [ ] Verify interactive candles, book, fills, open orders, balances and transaction history at mobile and desktop sizes.

## [EX-08 Define block encoding and hashing](https://github.com/Aarav-Shukla/crypto-exchange/issues/8)

**P1** · Depends on EX-01.

Specify genesis, headers, transactions and Merkle rules using OpenSSL.

### Acceptance criteria

- [ ] Test canonical bytes, SHA-256 vectors, odd leaf counts and tamper detection.

## [EX-09 Validate signed UTXO transfers](https://github.com/Aarav-Shukla/crypto-exchange/issues/9)

**P1** · Depends on EX-08.

Add wallets, signed spends, UTXO state and mempool checks.

### Acceptance criteria

- [ ] Reject invalid signatures, missing inputs, overspends, repeated inputs and conflicting pending spends.

## [EX-10 Mine and validate blocks](https://github.com/Aarav-Shukla/crypto-exchange/issues/10)

**P1** · Depends on EX-09.

Add proof of work, cumulative work, persistent storage and rollback.

### Acceptance criteria

- [ ] Reject invalid targets, roots and double spends.
- [ ] Test restart, ties and adoption of a heavier fork.

## [EX-11 Synchronize three nodes](https://github.com/Aarav-Shukla/crypto-exchange/issues/11)

**P1** · Depends on EX-10.

Implement TCP framing, peer discovery via configuration, broadcast and catch-up.

### Acceptance criteria

- [ ] Three Compose nodes with independent volumes converge after late join, partition and restart.
- [ ] Test malformed frames.

## [EX-12 Connect simulated settlement](https://github.com/Aarav-Shukla/crypto-exchange/issues/12)

**P1** · Depends on EX-07, EX-11.

Add deposit watcher, withdrawals, reconciliation and explorer.

### Acceptance criteria

- [ ] Test confirmation boundary, duplicate scans, crash retries and reorg freezes.
- [ ] Trace a withdrawal to its block in the UI.

## [EX-13 Measure and test end to end](https://github.com/Aarav-Shukla/crypto-exchange/issues/13)

**P0** · Depends on EX-07 (EX-11 and EX-12 for chain checks).

Automate seeded workloads and failure scenarios per benchmarks/README.md.

### Acceptance criteria

- [ ] Publish scripts, environment and raw samples for orders/s, latency percentiles and RSS.
- [ ] Include chain throughput and propagation when available.

## [EX-14 Prepare a reproducible demo](https://github.com/Aarav-Shukla/crypto-exchange/issues/14)

**P0** · Depends on EX-13.

Write a local deployment guide, walkthrough and troubleshooting notes.

### Acceptance criteria

- [ ] Rehearse from clean checkout, document limitations and link measured results.
- [ ] Demonstrate the exchange independently of nodes.
