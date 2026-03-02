# Architecture Notes

## Order Lifecycle Diagram
```text
Client Order -> Validate Order -> MatchingEngine
                                |
                                +-> Crosses spread? -> Yes -> Execute Trade(s)
                                |                         |
                                |                         +-> Book update
                                |
                                +-> No -> Insert into OrderBook (FIFO at level)
```

## Matching Logic Explanation
`MatchingEngine` executes orders using top-of-book matching loops:
1. Determine if incoming order can cross based on side, type, and best opposite price.
2. Match against FIFO head order at best opposite price level.
3. Create a `Trade` using resting order price (price-time precedence convention).
4. Decrease both quantities and remove filled resting orders.
5. Continue until incoming order is fully filled or cannot cross.
6. Rest remaining quantity only for unfilled limit orders.

## Data Structure Tradeoffs
Current implementation uses ordered maps of FIFO queues:
- `std::map<double, std::deque<Order>, std::greater<>>` for bids.
- `std::map<double, std::deque<Order>, std::less<>>` for asks.

Tradeoffs:
- Pros: deterministic ordering, straightforward best price access (`begin()`), natural FIFO per level.
- Cons: tree overhead vs flatter cache-friendly structures; double keys may require careful tick-size handling in real systems.

## Time Complexity Analysis
For current order-book operations:
- Insert limit order: `O(log P)` to find/create price level, `O(1)` push to deque.
- Best bid/ask lookup: `O(1)` via `begin()` on non-empty maps.
- Book printing: `O(P)` for traversing price levels.

`P` denotes number of active price levels.

## Cancellation Path
Cancellation searches bid and ask levels for a target order ID, removes it from the FIFO queue, and erases the level if empty.

Complexity is linear in active orders without an auxiliary ID index; this keeps code simple while preserving correctness.

## Trade Logging and Metrics
The engine appends each generated `Trade` into an internal history vector, enabling post-trade analytics without recomputing matching events.

Computed metrics include total traded volume, VWAP-style average trade price, and top-of-book spread when available.

## Simulation and Performance
The simulation driver injects pseudo-random order flow and measures wall-clock processing time with `std::chrono::high_resolution_clock`.

This provides a baseline for profiling and future optimizations such as lock-free ingress queues, sharded books, or symbol-partitioned matching threads.
