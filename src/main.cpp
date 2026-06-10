#include <iostream>
#include "Backtester.h"
#include"OHLCV.h"
#include"StraddleStrategy.h"
#include "Portfolio.h"
#include "Performance.h"

int main() {
	std::cout << "Options Strategy Backtester\n";
	
	//loading data
	std::string datapath = "../../data/raw/aapl_ohlcv.csv";
	auto bars = OHLCVParser::load(datapath);
	if (bars.empty()) {
		std::cerr << "No data loaded. Run scripts/pull_data.py first.\n";
		return 1;
	}

	std::cout << "Loaded " << bars.size() << " bars\n";

	//creating strategy
	StraddleStrategy strategy(5,0.005);

	//creating backtester
	Backtester backtester(bars, strategy);

	//run
	backtester.run();

	//print summary
	Performance::printSummary(backtester.portfolio().equityCurve());
}