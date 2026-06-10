#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <fstream>
#include <filesystem>
#include "Portfolio.h"
#include "Option.h"
#include "OHLCV.h"

using namespace Catch::Matchers;

static OHLCV makeBar(double close) {
    OHLCV bar;
    bar.date = "2024-01-01";
    bar.open = close;
    bar.high = close;
    bar.low = close;
    bar.close = close;
    bar.volume = 1000000;
    return bar;
}

// helper — builds a simple call option
static Option makeCall(double strike, double premium, int qty = 1) {
    Option o;
    o.type = "call";
    o.strike = strike;
    o.expiry = 0.02;
    o.premium = premium;
    o.quantity = qty;
    return o;
}

static Option makePut(double strike, double premium, int qty = 1) {
    Option o;
    o.type = "put";
    o.strike = strike;
    o.expiry = 0.02;
    o.premium = premium;
    o.quantity = qty;
    return o;
}

TEST_CASE("Portfolio cash decreases by premium on enter", "[portfolio][enter]") {
    Portfolio p;
    OHLCV bar = makeBar(150.0);
    Option call = makeCall(150, 3.0);

    p.enter({ call }, bar);

    // started with 100000, paid 3.0 premium
    REQUIRE_THAT(p.totalReturn(),
        WithinAbs((100000.0 - 3.0 - 100000.0) / 100000.0 * 100, 1e-4));
}

TEST_CASE("Long call P&L is positive when spot above strike", "[portfolio][pnl]") {
    Portfolio p;
    OHLCV entryBar = makeBar(150.0);
    Option call = makeCall(150, 3.0);  // paid 3.0 premium
    p.enter({ call }, entryBar);

    // spot moves to 160 — call pays 160-150=10, net pnl = 10-3 = 7
    OHLCV exitBar = makeBar(160.0);
    REQUIRE_THAT(p.currentPNL(exitBar), WithinAbs(7.0, 1e-4));
}

TEST_CASE("Long call P&L is negative when spot below strike", "[portfolio][pnl]") {
    Portfolio p;
    OHLCV entryBar = makeBar(150.0);
    Option call = makeCall(150, 3.0);
    p.enter({ call }, entryBar);

    // spot stays at 145 — call expires worthless, lose premium
    OHLCV exitBar = makeBar(145.0);
    REQUIRE_THAT(p.currentPNL(exitBar), WithinAbs(-3.0, 1e-4));
}

TEST_CASE("Portfolio equity curve grows after profitable exit", "[portfolio][exit]") {
    Portfolio p;
    p.enter({ makeCall(150, 3.0) }, makeBar(150.0));
    p.exit(makeBar(160.0));  // call worth 10, paid 3 → profit 7

    const auto& curve = p.equityCurve();
    REQUIRE(curve.size() == 2);
    REQUIRE(curve.back() > curve.front());
}

TEST_CASE("Straddle P&L correct when spot moves up significantly", "[portfolio][straddle]") {
    Portfolio p;
    OHLCV entry = makeBar(150.0);

    // long straddle: buy call + put at strike 150, pay 3+3=6 total
    Option call = makeCall(150, 3.0);
    Option put = makePut(150, 3.0);
    p.enter({ call, put }, entry);

    // spot moves to 165 — call pays 15, put pays 0, net = 15 - 6 = 9
    REQUIRE_THAT(p.currentPNL(makeBar(165.0)), WithinAbs(9.0, 1e-4));
}