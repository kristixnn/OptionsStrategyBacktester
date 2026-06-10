#pragma once
#include "OHLCV.h"
#include "Option.h"
#include "Strategy.h"
#include "Portfolio.h"
#include <vector>

class Backtester {
public:
	Backtester(const std::vector<OHLCV>& data, Strategy& strategy);
	void run();
	const Portfolio& portfolio() const;
private:
	std::vector<OHLCV> _data;
	Strategy& _strategy;
	Portfolio _portfolio;
};


