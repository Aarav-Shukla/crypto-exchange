# Design for the simulated exchange

The C++ order book stores and cancels resting orders on both sides and matches
incoming limit buys. The caller handles unfilled lots and serializes access.
The backend integration, accounting and settlement flows below are planned.

## Ownership and command flow

```text
Next.js terminal -- REST --> FastAPI --> ordered command queue --> C++ via pybind11
       ^                        |                                   |
       |                        +-- PostgreSQL <-- proposed changes-+
       +----- WebSocket snapshots and committed deltas
                                |
                       settlement adapter
                                |
                      node A <--> B <--> C
```

1. FastAPI authenticates the simulated account, validates decimal strings against
   the market scale and requires a client request ID. Reject fractional ticks,
   nonpositive sizes and overflow before mutating anything.
2. One writer assigns a sequence number. Only that writer touches the book and
   balances. Queue order breaks timestamp ties. Concurrent arrival order can
   vary, so replay uses recorded sequences. Run one API worker and use a
   PostgreSQL advisory lock to prevent a second writer. Bound the queue and
   return a retryable error when full.
3. C++ plans fills, reservations and releases against the current state.
   FastAPI persists the command, result, order changes, trades and balanced
   postings in one database transaction. Apply the plan in memory after commit,
   then acknowledge and publish sequenced updates. A failed commit discards the
   plan. On ambiguous commit or failed apply, pause writes and rebuild from
   committed records before serving. Duplicate requests return the stored result.
4. Clients fetch a snapshot with its sequence, buffer deltas during fetch and
   resnapshot on gaps. Disconnect slow consumers. Keep account events private.
   Build OHLC candles from committed trades.

One writer simplifies reasoning about reservations and replay. Database commits
limit end-to-end throughput. Measure native execution separately before batching.

## Book and accounting

Both price maps sort in ascending order. The best bid comes from `bids_.rbegin()`
and the best ask from `asks_.begin()`. Each price holds a FIFO `std::list`
so an ID hash index can retain stable level and order iterators. A queue alone
makes middle cancellation linear. With L levels, N live orders and F fills,
insert costs O(log L), lookup and iterator cancellation average amortized O(1),
and sweeping best levels costs amortized O(F + 1) plus insertion of any remainder.
Hash collisions can degrade lookup to O(N). Storage is O(N + L), excluding history.

Match at the resting price. Limit remainders rest, market remainders expire.
Use int64 lots and quote units per lot with checked multiplication and sums.
Reserve sell lots or limit price times buy lots. A market buy requires a maximum
spend. Release unused holds on price improvement, cancellation or expiry.
For example, buying two lots limited at 105 against an ask of 100 reserves
210 quote units, pays 200 and releases 10. Transfer two base lots in reverse.

| Proposed record | Identity and invariant |
| --- | --- |
| Account, market | Account ID, market ID with immutable tick and lot scales |
| Command | Sequence PK, unique (account, request ID), payload digest and result |
| Order | ID, owner, side, type, price, remaining lots, sequence and state |
| Trade | Sequence and fill index, maker, taker, price and lots |
| Journal and postings | Event ID, account, asset, available/reserved bucket, signed units. Sum to zero per asset per event |
| Chain transfer | Unique deposit outpoint or withdrawal request ID, amount, block hash, state |

Balances are projections of postings. Include system counterparties for funding.
Never allow negative user buckets. Reconcile projections against the journal
on restart and compare replayed open quantities with stored orders.

## Chain and settlement

Each of three Compose nodes has its own volume, UTXO set, mempool and TCP peers.
Specify canonical byte encoding and a fixed genesis before hashing. Use OpenSSL
SHA-256 for transaction IDs, Merkle commitments and headers, and library
signatures for ownership. Validate amounts, signatures, unspent inputs and
duplicate spends within each candidate block. Recheck mempool entries on tip
changes. Validate parent, target, proof of work and Merkle root before adoption.
Bound message sizes, deduplicate broadcasts and request missing ancestors.
Choose the valid branch with greatest cumulative work, keeping the local tip
on ties. Persist blocks and undo information to roll back to a common ancestor
and apply the winning branch. This private network provides no real economic security.

Trades settle internally. Only the simulated base asset crosses the chain.
Proposed policy counts the inclusion block as confirmation one.

- Watch assigned addresses. At three canonical confirmations, credit each
  (transaction ID, output index) once in the same transaction as the journal
  entry and scan checkpoint. Recheck block hashes on restart.
- Discard orphaned pending deposits. Freeze affected accounts after a credited
  orphan, cancel holds and reconcile with compensating postings. Require manual
  review for spent funds or reappearing credits. Preserve the audit trail.
- Reserve withdrawals before signing. Persist selected inputs and signed bytes
  before broadcast. Retry identical bytes, finalize after three confirmations,
  and hold uncertain or reorganized withdrawals for reconciliation.

Three confirmations are a demo threshold. Deeper reorganizations remain possible.
Key custody, hostile-network resilience and production availability are out of scope.
