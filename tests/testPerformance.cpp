#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <fstream>
#include <filesystem>
#include "Performance.h"

using namespace Catch::Matchers;



TEST_CASE("Sharpe ratio is zero when returns are flat", "[performance][sharpe]") {
    // identical returns → std deviation is 0 → sharpe is 0
    std::vector<double> returns = { 0.01, 0.01, 0.01, 0.01, 0.01 };
    double sharpe = Performance::sharpeRatio(returns);
    REQUIRE_THAT(sharpe, WithinAbs(0.0, 1e-6));
}

TEST_CASE("Sharpe ratio is negative when mean return is below risk free rate", "[performance][sharpe]") {
    // all returns are negative → sharpe must be negative
    std::vector<double> returns = { -0.01, -0.02, -0.01, -0.03, -0.01 };
    double sharpe = Performance::sharpeRatio(returns);
    REQUIRE(sharpe < 0.0);
}

TEST_CASE("Max drawdown is zero for monotonically increasing equity curve", "[performance][drawdown]") {
    // curve only goes up → no drawdown
    std::vector<double> curve = { 100, 105, 110, 115, 120 };
    REQUIRE_THAT(Performance::maxDrawdown(curve), WithinAbs(0.0, 1e-9));
}

TEST_CASE("Max drawdown computed correctly for known curve", "[performance][drawdown]") {
    // peak is 100, drops to 80 → drawdown = (100-80)/100 = 0.20
    std::vector<double> curve = { 100, 95, 80, 85, 90 };
    REQUIRE_THAT(Performance::maxDrawdown(curve), WithinAbs(0.20, 1e-6));
}

TEST_CASE("Win rate is 100 when all returns positive", "[performance][winrate]") {
    std::vector<double> returns = { 0.01, 0.02, 0.005, 0.03 };
    REQUIRE_THAT(Performance::winRate(returns), WithinAbs(100.0, 1e-6));
}

TEST_CASE("Win rate is 0 when all returns negative", "[performance][winrate]") {
    std::vector<double> returns = { -0.01, -0.02, -0.005 };
    REQUIRE_THAT(Performance::winRate(returns), WithinAbs(0.0, 1e-6));
}

TEST_CASE("Win rate is 50 for half positive half negative", "[performance][winrate]") {
    std::vector<double> returns = { 0.01, -0.01, 0.02, -0.02 };
    REQUIRE_THAT(Performance::winRate(returns), WithinAbs(50.0, 1e-6));
}

TEST_CASE("Empty returns returns zero sharpe", "[performance][edge]") {
    std::vector<double> empty = {};
    REQUIRE_THAT(Performance::sharpeRatio(empty), WithinAbs(0.0, 1e-9));
}