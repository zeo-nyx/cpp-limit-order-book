# cpp-limit-order-book

## Project Overview
`cpp-limit-order-book` is a modern C++ matching engine simulation that models a simplified exchange limit order book. The implementation is delivered in phases so each milestone can be compiled and reviewed independently.

## System Architecture
The system is organized into core domain entities (`Order`, `Trade`), stateful market state (`OrderBook`), and orchestration (`MatchingEngine`).

## Phase Breakdown
- Phase 1: Order Model
- Phase 2: Order Book Structure
- Phase 3: Matching Logic
- Phase 4: Order Cancellation
- Phase 5: Trade Logging & Metrics
- Phase 6: Market Simulation

## Phase 1: Order Model
Phase 1 introduces the canonical `Order` domain model:
- Strongly typed enums for side (`BUY`/`SELL`) and order type (`LIMIT`/`MARKET`).
- Constructor-level validation for zero IDs, zero quantity, and invalid prices.
- Immutable-by-interface design (getters only) for safer state handling.
- Stream output operator for diagnostics and simulation logging.

## Phase 2: Order Book Structure
Phase 2 introduces a functioning limit order book with price-time priority semantics.

Data structure:
- `bids`: `std::map<double, std::deque<Order>, std::greater<>>`
- `asks`: `std::map<double, std::deque<Order>, std::less<>>`

Why this works:
- Price priority is guaranteed by map ordering:
  - Highest bid appears first.
  - Lowest ask appears first.
- Time priority (FIFO) is guaranteed within each price level using `std::deque` and insertion via `push_back`.

Capabilities added:
- `add_limit_order(const Order&)`
- `print_book(std::ostream&)`
- `get_best_bid()` / `get_best_ask()`


## Phase 3: Matching Logic
Phase 3 adds the matching engine and trade generation.

Implemented rules:
- **Market orders** immediately consume opposite-side liquidity until fully filled or the book is empty.
- **Limit orders** execute only when crossing:
  - Buy limit crosses when `price >= best ask`
  - Sell limit crosses when `price <= best bid`
- **Partial fills** are supported by decrementing both resting and incoming order quantities.

Trade representation:
- `Trade` records `buy_order_id`, `sell_order_id`, `price`, `quantity`, and `timestamp`.

Book integrity:
- Fully filled resting orders are removed from the head of their FIFO level.
- Empty price levels are erased from the map.

## Phase 4: Order Cancellation
Phase 4 introduces deterministic order cancellation by ID.

Capabilities added:
- `cancel_order(order_id)` on the matching engine.
- Scan and removal from the correct side/price level queue.
- Automatic cleanup of empty price levels after cancel.
- Safe handling of invalid cancellations via boolean success/failure return.

Complexity notes:
- Current implementation is `O(P + N)` in the worst case (scan levels and orders).
- This is acceptable for educational clarity; production engines often maintain order-id indices for near-`O(1)` location.

## Phase 5: Trade Logging & Metrics
Phase 5 introduces persistent trade analytics.

Capabilities added:
- `std::vector<Trade> trade_history` maintained by `MatchingEngine`.
- `print_trade_history()` for deterministic trade audit output.
- `compute_basic_metrics()` providing:
  - total volume traded,
  - volume-weighted average trade price,
  - current bid-ask spread (when both sides exist).

Microstructure relevance:
- Total volume indicates executed liquidity throughput.
- Average execution price summarizes realized fills.
- Spread approximates instantaneous market tightness.

## How Matching Works
Orders are processed by `MatchingEngine::submit_order`, which repeatedly checks crossing conditions against top-of-book prices and generates one `Trade` per fill event.

## How to Build
```bash
mkdir -p build
cd build
cmake ..
make
```

## How to Run Simulation
```bash
./cpp-limit-order-book
```


## Phase 6: Market Simulation
Phase 6 adds randomized order-flow simulation for throughput and behavior testing.

Simulation features:
- Random side selection (buy/sell).
- Random quantity distribution.
- Random limit prices in a configured range.
- Mixed flow with configurable market/limit ratio.
- 10,000-order event loop using deterministic RNG seed for reproducibility.
- End-to-end timing via `std::chrono`.

Outputs:
- Total trades generated.
- Total volume traded.
- Average execution price.
- Final spread.
- Total execution time.

Performance considerations:
- Tree-based maps provide deterministic semantics but non-trivial allocator/cache overhead.
- Throughput can be improved with custom allocators, price-index compression, and reduced branching in hot paths.

## Future Improvements
- Latency optimization and cache-aware data structures.
- Multi-threaded matching pipeline.
- Lock-free queues for market data and order ingress.
