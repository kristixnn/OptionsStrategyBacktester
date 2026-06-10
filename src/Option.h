#pragma once
#include <string>
#include <algorithm>

struct Option {
	std::string type;
	double strike;
	double expiry;
	double premium;
	int quantity;

	double intristicValue(double spot) const {
		if (type == "call") return std::max(spot - strike, 0.0);
		if (type == "put") return std::max(strike - spot, 0.0);
		return 0.0;
	}
	double pnl(double spot) const{
		return quantity * (intristicValue(spot) - premium);
	}

};

