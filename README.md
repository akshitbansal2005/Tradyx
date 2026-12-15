# Tradyx - C++ Limit Order Book & Matching Engine

**Tradyx** is a modular and deterministic limit order book engine built in modern C++. It simulates the core mechanics of electronic financial markets by processing buy and sell orders through a price-time priority matching system.

The engine supports limit orders, market orders, partial executions, order cancellations, and Immediate-or-Cancel (IOC) handling, providing a practical implementation of fundamental trading system concepts.

> An educational trading systems project focused on order matching, execution logic, and efficient data structures. No reproducible performance benchmark or latency claim is provided.

## Key Features

- **Price-Time Priority Matching:** Executes orders at the best available price, prioritizing earlier orders within the same price level (FIFO).
- **Efficient Order Cancellation:** Uses an order lookup table with stored list iterators, enabling expected O(1) average-time cancellation lookup.
- **Limit Order Processing:** Supports Good-Till-Cancelled (GTC) and Immediate-or-Cancel (IOC) time-in-force policies.
- **Market Order Execution:** Sweeps available liquidity across multiple price levels until the order is filled or available liquidity is exhausted.
- **Partial Order Execution:** Supports orders being filled across multiple incoming orders while maintaining their remaining quantities.
- **Order Book Visualization:** Interactive CLI displays bid/ask depth, best bid, best ask, and bid-ask spread.
- **Unit Testing:** Includes a test suite with 22 assertions covering core matching engine functionality.

## Architecture

Tradyx uses an organized data structure design to maintain and process the order book efficiently.

- **Ordered Maps:** Maintains bid and ask price levels in sorted order, allowing access to the best available prices.
- **FIFO Queues:** Each price level maintains orders in arrival order to enforce time priority.
- **Order Lookup Table:** Maintains order references and stored list iterators to support efficient cancellation.
- **Matching Engine:** Processes incoming orders, identifies executable counterparties, handles partial fills, and generates trades.

### Order Matching Workflow

1. An incoming buy or sell order enters the matching engine.
2. The engine checks the opposite side of the order book for executable orders.
3. Orders are matched according to price-time priority.
4. Executed quantities are removed from the book, while unfilled quantities are handled according to the order's time-in-force policy.
5. Generated trades and updated order book state reflect the execution.

## Project Structure

```text
Tradyx/
├── include/
│   ├── types/
│   ├── orders/
│   ├── trades/
│   ├── price_levels/
│   └── order_book/
├── src/
│   ├── matching logic
│   └── CLI demo
├── tests/
│   └── order book unit tests
├── CMakeLists.txt
├── Makefile
└── LICENSE
```

*Directory names are illustrative; adjust them to match the actual repository structure.*

## Build and Run

### Prerequisites

- C++17 or later compiler (GCC 6.3+ compatibility, where supported by the implementation).
- GNU Make or CMake.

### Using Make

```bash
# Build and run unit tests
make run-tests

# Build and run interactive demo
make run-demo

# Remove generated build artifacts
make clean
```

### Using CMake

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the build directory according to your configured target.

## Demo

The interactive CLI demonstrates order submission and matching behavior by displaying:

- Current bid and ask price levels.
- Available quantities at each price level.
- Best bid and best ask prices.
- Current bid-ask spread.
- Order book updates after executions.

## Technical Concepts

- Modern C++ and STL containers
- Ordered maps and linked lists
- Hash maps and iterator-based lookup
- Price-time priority matching
- Order lifecycle management
- Market microstructure fundamentals
- Unit testing and build automation

## Limitations

- Designed as an educational matching engine, not a production exchange.
- No networking, exchange connectivity, or persistent order storage.
- No reproducible latency or throughput benchmarks.
- Does not claim production-grade high-frequency trading performance.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
