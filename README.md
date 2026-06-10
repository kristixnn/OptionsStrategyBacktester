# Options Strategy Backtester

A C++ event-driven backtester for options strategies using real historical AAPL price data. Implements a long straddle strategy — buying ATM calls and puts simultaneously — priced with Black-Scholes, tracked through a portfolio P&L engine, and evaluated with standard performance metrics (Sharpe ratio, max drawdown, win rate).

---

## What this project does

Given 5 years of daily OHLCV data pulled from Yahoo Finance, the backtester:

1. **Loads and validates** historical price bars — filters out zero-price and zero-volume rows
2. **Runs an event-driven loop** — replays bars one at a time, calling the strategy's entry and exit logic on each bar
3. **Enters a long straddle** when the close price is within 0.5% of a round number (e.g. 150.00, 155.00) — buying one ATM call and one ATM put priced with Black-Scholes
4. **Exits after a fixed holding period** — closes the position after 5 trading days regardless of P&L
5. **Tracks portfolio P&L** — cash balance, equity curve, and per-trade results
6. **Reports performance metrics** — Sharpe ratio, max drawdown, win rate, total return

---

## Backtest results (AAPL, 5 years)

```
OHLCVParser: loaded 1256 bars, skipped 0
Entries: 158   Exits: 157
=== Performance Summary ===
Sharpe Ratio:  -2.5855
Max Drawdown:  0.7849%
Win Rate:      48.7261%
Final Equity:  99212.0883
Total Return:  -0.7816%
```

The strategy is slightly unprofitable over the 5-year period. The result is meaningful and expected — see Known Limitations for why.

---

## The math

### Long straddle

A long straddle buys both a call and a put at the same strike and expiry. The position profits when the underlying moves significantly in either direction — the move just needs to exceed the total premium paid.

```
Payoff at expiry:
  Call leg: max(S - K, 0) - call_premium
  Put leg:  max(K - S, 0) - put_premium
  Total:    max(S - K, 0) + max(K - S, 0) - (call_premium + put_premium)
```

The straddle breaks even when the stock moves by more than the total premium paid in either direction. In this implementation, legs are priced using Black-Scholes with a fixed volatility assumption of 25%.

### Entry rule

The strategy enters when the close price is within 0.5% of the nearest round number (rounded to the nearest $5):

```
rounded  = round(close / 5.0) * 5.0
distance = |close - rounded| / close
enter if distance < 0.005
```

The intuition: prices near round numbers often represent support/resistance levels where large moves are more likely — making a straddle more valuable.

### Exit rule

Exit after `daysToHold` bars (default 5 trading days). No early exit based on P&L.

### Sharpe ratio

```
Sharpe = (mean_return - risk_free_rate) / std_deviation
```

Computed on per-trade returns. Not annualised — reported as a raw ratio across the trade sample. A Sharpe below zero means the strategy destroys risk-adjusted value relative to the risk-free rate.

### Max drawdown

```
drawdown(t) = (peak_equity_up_to_t - equity(t)) / peak_equity_up_to_t
max_drawdown = max over all t of drawdown(t)
```

Measures the worst peak-to-trough decline in the equity curve. 0.78% indicates the strategy never experienced a severe sustained loss — consistent with small per-trade losses rather than catastrophic ones.

---

## Project structure

```
OptionsStrategyBacktester/
├── CMakeLists.txt
├── README.md
├── data/
│   └── raw/
│       └── aapl_ohlcv.csv        ← Yahoo Finance download (gitignored)
├── scripts/
│   └── pull_data.py              ← Downloads 5 years of AAPL daily OHLCV
├── src/
│   ├── main.cpp                  ← Orchestration: load → backtest → report
│   ├── OHLCV.h/cpp               ← Price bar struct and CSV loader
│   ├── Option.h                  ← Option contract struct with P&L helpers
│   ├── Strategy.h                ← Abstract base class — entry/exit interface
│   ├── StraddleStrategy.h/cpp    ← Concrete strategy: long straddle
│   ├── Portfolio.h/cpp           ← Cash, positions, equity curve tracking
│   ├── Backtester.h/cpp          ← Event loop engine
│   └── Performance.h/cpp         ← Sharpe, drawdown, win rate, summary
├── math/                         ← Reused from options pricer
│   ├── blackScholes.h/cpp
│   └── Greeks.h/cpp
└── tests/
    ├── CMakeLists.txt
    ├── testOHLCV.cpp             ← Loading and parsing correctness
    ├── testPortfolio.cpp         ← Cash tracking, P&L, equity curve
    └── testPerformance.cpp       ← Sharpe, drawdown, win rate with known inputs
```

---

## Dependencies

- C++17 compiler (MSVC, GCC, or Clang)
- CMake 3.20+
- Python 3.x with `yfinance` and `pandas`

```bash
pip install yfinance pandas
```

---

## Build instructions

```bash
git clone https://github.com/yourusername/options-strategy-backtester.git
cd options-strategy-backtester
mkdir build && cd build
cmake ..
cmake --build .
```

Catch2 is fetched automatically via CMake FetchContent.

---

## Running the backtester

**Step 1 — Pull market data**
```bash
python scripts/pull_data.py
```
Downloads 5 years of daily AAPL OHLCV data to `data/raw/aapl_ohlcv.csv`.

**Step 2 — Run**
```bash
.\build\Debug\backtester.exe      # Windows
./build/backtester                # Linux/macOS
```

---

## Running the tests

```bash
cd build
ctest --output-on-failure
.\tests\Debug\tests.exe
```

Expected:
```
All tests passed (22 assertions in 15 test cases)
```

| File | Tests | What is verified |
|---|---|---|
| testOHLCV.cpp | 2 | Bar count, field parsing correctness |
| testPortfolio.cpp | 5 | Cash on entry, call/put P&L, equity curve direction, straddle P&L |
| testPerformance.cpp | 8 | Sharpe sign, drawdown magnitude, win rate at 0/50/100%, edge cases |

---

## Key design decisions

**Why is `Strategy` an abstract base class?** `Backtester` takes a `Strategy&` reference — it never knows which concrete strategy it's running. This means any new strategy (iron condor, bull spread, momentum) can be plugged in without touching `Backtester`. The event loop, portfolio tracking, and performance reporting all stay the same regardless of strategy.

**Why does `Backtester` take `Strategy&` and not `StraddleStrategy&`?** Coupling `Backtester` to a specific strategy would make it useless for anything else. Polymorphism through the abstract interface is what makes the engine reusable. The cost is that every method the backtester calls must be declared virtual in `Strategy` — including `onBar()` and `reset()` which exist because the backtester needs to notify the strategy of time passing and position resets without knowing the strategy's internals.

**Why is `Performance` all static methods?** Performance metrics are pure functions of the equity curve — they carry no state between calls. Static methods make this explicit: there is nothing to construct, no object to manage, just input data in and a number out.

**Why is `Option` a struct with inline methods rather than a class?** `Option` is a data container with two small calculations (`intrinsicValue` and `pnl`) that depend only on its own fields. Making it a struct with inline helpers keeps it simple and avoids the overhead of a separate `.cpp` file for two one-liners. The rule of thumb: if a type is primarily data with at most a few derived values, use a struct.

---

## Known limitations

**Fixed volatility assumption.** Every straddle is priced using `σ = 0.25` regardless of when the trade occurs. AAPL's realised volatility varies significantly — during low-vol regimes the strategy overpays for options and loses money, during high-vol regimes it underpays. Plugging in the implied vol surface from the [vol surface builder](https://github.com/yourusername/vol-surface-builder) for each trade date would price options more accurately and likely improve results.

**No transaction costs.** Real options trades incur bid-ask spread costs (typically $0.05–$0.20 per contract for liquid names), commissions, and slippage. A strategy with a -0.78% total return before costs would be further negative after them.

**No position sizing.** Every trade is one contract regardless of portfolio size or estimated edge. Kelly sizing or fixed fractional sizing based on estimated win rate and payoff ratio would improve risk-adjusted returns.

**Naive entry rule.** The round-number proximity rule has no empirical basis for predicting large moves. A more sophisticated entry could use realised vol, IV rank, or earnings proximity as a signal.

**Single position at a time.** The backtester holds at most one straddle at a time. A real implementation would allow multiple concurrent positions with appropriate correlation and margin tracking.

**No early exit.** The strategy holds for exactly `daysToHold` bars regardless of P&L. A trailing stop or profit target would avoid giving back gains on winning trades.

---

## References

- Hull, J. — *Options, Futures, and Other Derivatives* — Chapters 15, 17 (options pricing and Greeks)
- Chan, E. — *Algorithmic Trading* — Chapters 1–3 (backtesting methodology and pitfalls)
- Natenberg, S. — *Option Volatility and Pricing* — Part III (strategy mechanics)
- Black & Scholes (1973) — *The Pricing of Options and Corporate Liabilities*
