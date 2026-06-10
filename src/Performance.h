#pragma once

#include<vector>

class Performance {
public:
	static double sharpeRatio(const std::vector<double>& returns, double riskFreeRate = 0.05);
	static double maxDrawdown(const std::vector<double>& equityCurve);
	static double winRate(const std::vector<double>& returns);
	static void printSummary(const std::vector<double>& equityCurve);
};

