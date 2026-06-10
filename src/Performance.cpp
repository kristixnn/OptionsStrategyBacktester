#include "Performance.h"
#include <cmath>
#include <iomanip>
#include <iostream>
double Performance::sharpeRatio(const std::vector<double>& returns, double riskFreeRate) {
	if (returns.empty()) return 0.0;
	double mean = 0.0;
	for (double r : returns) mean += r;
	mean /= returns.size();

	double variance = 0.0;
	for (double r : returns) variance += (r - mean) * (r - mean);
	variance /= returns.size();
	double stddev = std::sqrt(variance);
	if (stddev < 1e-10) return 0.0;
	return(mean - riskFreeRate / 252.0) / stddev;
}
double Performance::maxDrawdown(const std::vector<double>& equityCurve) {
	if (equityCurve.empty()) return 0.0;
	double peak = equityCurve[0];
	double maxDD = 0.0;
	for (double value : equityCurve) {
		if (value > peak) peak = value;
		double drawdown = (peak - value) / peak;
		if (drawdown > maxDD) maxDD = drawdown;
	}
	return maxDD;
}
double Performance::winRate(const std::vector<double>& returns) {
	if (returns.empty()) return 0.0;
	int wins = 0;
	for (double r : returns)
		if (r > 0.0) wins++;

	return (double)wins / returns.size() * 100.0;
}
void Performance::printSummary(const std::vector<double>& equityCurve) {
	if (equityCurve.size() < 1) {
		std::cout << "Not enough data\n";
		return;
	}

	// convert equity curve to period returns
	std::vector<double> returns;
	for (int i = 1; i < (int)equityCurve.size(); i++) {
		double r = (equityCurve[i] - equityCurve[i - 1]) / equityCurve[i - 1];
		returns.push_back(r);
	}

	std::cout << std::fixed << std::setprecision(4);
	std::cout << "=== Performance Summary ===\n";
	std::cout << "Sharpe Ratio:  " << sharpeRatio(returns) << "\n";
	std::cout << "Max Drawdown:  " << maxDrawdown(equityCurve) * 100 << "%\n";
	std::cout << "Win Rate:      " << winRate(returns) << "%\n";
	std::cout << "Final Equity:  " << equityCurve.back() << "\n";
	std::cout << "Total Return:  "
		<< (equityCurve.back() - equityCurve.front())
		/ equityCurve.front() * 100 << "%\n";
}