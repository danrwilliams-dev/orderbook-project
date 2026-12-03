# C++17 Limit Order Book

A low-latency, zero-dependency C++17 Limit Order Book (LOB) implementing price-time priority matching, market orders, and order cancellation.

## Overview

- **Language & Standard:** C++17 (`-std=c++17`), zero external runtime dependencies.
- **Matching Policy:** Price-time priority (FIFO within each price level).
- **Design:** Core `Book` engine is decoupled from I/O (`std::cout` is isolated to the driver/tests).
- **Testing:** Verified by 18 unit tests covering limit fills, partial fills, market sweeps, invalid inputs, and cancellations.

---

## Architecture (MVP Baseline)

### Data Model
- `Order` (`include/orderbook/Order.hpp`): 16-byte struct (`id`, `price`, `units`, `isBuy` + padding).
- `Trade` (`include/orderbook/Trade.hpp`): Execution record (`buyID`, `sellID`, `price`, `units`).
- `Book` (`include/orderbook/Book.hpp`, `src/book.cpp`):
  - **Bids:** `std::map<int, std::list<Order>, std::greater<int>>` (highest price first)
  - **Asks:** `std::map<int, std::list<Order>>` (lowest price first)
  - **Order Index:** `std::unordered_map<int, OrderLocation>` for fast order lookup by ID

### Time Complexity (Current MVP)

| Operation | Complexity | Notes |
| --- | --- | --- |
| `bestBid()` / `bestAsk()` | $O(1)$ | Direct access via `begin()` |
| `hasOrder(id)` | $O(1)$ avg | `std::unordered_map` lookup |
| `cancel(id)` | $O(\log P)$ | $O(1)$ ID lookup + $O(\log P)$ price-level lookup + $O(1)$ list erase |

> *$P$ = active price levels.

---

## Build & Run

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Run Unit Tests
```bash
# Linux / macOS
./build/book_tests

# Windows (MSVC)
.\build\Release\book_tests.exe
```

### Run Demo
```bash
# Linux / macOS
./build/orderbook

# Windows (MSVC)
.\build\Release\orderbook.exe
```

---

## Next Steps

- **Benchmarking:** Measure order matching latency and throughput over large synthetic order streams.
- **Order Modification & $O(1)$ Cancel:** Add `modifyOrder()` and store price-level iterators in `OrderLocation` so `cancel()` avoids re-searching `std::map`.
- **Memory Optimization:** Explore pre-allocated containers (e.g., `std::vector` / object pools) to reduce dynamic heap allocations per order.
