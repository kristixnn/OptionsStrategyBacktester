#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <fstream>
#include <filesystem>
#include "OHLCV.h"

using namespace Catch::Matchers;

static std::string writeTempCSV(const std::string& content) {
	std::string path = "test_ohlcv.csv";
	std::ofstream f(path);
	f << content;
	return path;
}

static void cleanup() {
	std::filesystem::remove("test_ohlcv.csv");
}

TEST_CASE("OHLCVParser loads correct number of bars", "[ohlcv]") {
	std::string csv =
		"date,open,high,low,close,volume\n"
		"2024-01-02,185.00,186.50,184.00,185.50,50000000\n"
		"2024-01-03,185.50,187.00,185.00,186.00,45000000\n"
		"2024-01-04,186.00,186.50,183.00,184.00,60000000\n";

	auto bars = OHLCVParser::load(writeTempCSV(csv));
	REQUIRE(bars.size() == 3);
	cleanup();
}
TEST_CASE("OHLCVParser parses fields correctly", "[ohlcv]") {
	std::string csv =
		"date,open,high,low,close,volume\n"
		"2024-01-02,185.00,186.50,184.00,185.50,50000000\n";

	auto bars = OHLCVParser::load(writeTempCSV(csv));
	REQUIRE(bars.size() == 1);

	const auto& b = bars[0];
	REQUIRE(b.date == "2024-01-02");
	REQUIRE_THAT(b.open, WithinAbs(185.00, 1e-9));
	REQUIRE_THAT(b.high, WithinAbs(186.50, 1e-9));
	REQUIRE_THAT(b.low, WithinAbs(184.00, 1e-9));
	REQUIRE_THAT(b.close, WithinAbs(185.50, 1e-9));
	REQUIRE(b.volume == 50000000);
	cleanup();
}