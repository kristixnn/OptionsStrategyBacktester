#pragma once

#include "OHLCV.h"
#include "Option.h"
#include <vector>
class Portfolio {
public:
	void enter(const std::vector<Option>& position, const OHLCV& bar);
	void exit(const OHLCV& bar);

	double currentPNL(const OHLCV& bar) const;
	double totalReturn() const;

	const std::vector<double>& equityCurve() const;

private:
	double _initialCash = 100000.0;
	double _cash = 100000.0;

	std::vector<Option> _positions;
	std::vector<double> _equityCurve;

	double positionValue(double spot) const;
};


