#include "Portfolio.h"
#include <vector>

void Portfolio::enter(const std::vector<Option>& position, const OHLCV& bar) {
	//accessing objects in vector -> const auto&
	for (const auto& option:position)
	{
		_cash -= option.premium * option.quantity;
		_positions.push_back(option);
	}
	_equityCurve.push_back(_cash+positionValue(bar.close));
}
void Portfolio::exit(const OHLCV& bar) {
	_cash += positionValue(bar.close);
	_positions.clear();
	_equityCurve.push_back(_cash);
}
double Portfolio::currentPNL(const OHLCV& bar) const{
	return positionValue(bar.close);
}
double Portfolio::totalReturn() const {
	return (_cash - _initialCash) / _initialCash * 100;
}
const std::vector<double>& Portfolio::equityCurve() const {
	return _equityCurve;
}
double Portfolio::positionValue(double spot) const{
	double total = 0.0;
	for (const auto& option:_positions)
	{
		total += option.pnl(spot);
	}
	return total;
}