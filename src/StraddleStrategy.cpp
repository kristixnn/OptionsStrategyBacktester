#include "StraddleStrategy.h"
#include "../math/BlackScholes.h"
#include "../math/Greeks.h"
StraddleStrategy::StraddleStrategy(int daysToHold, double entryThreshold):
	_daysToHold(daysToHold),_entryThreshold(entryThreshold)
{

}
bool StraddleStrategy::shouldEnter(const OHLCV& bar) {
	if (_inPosition) return false;
	double rounded = std::round(bar.close / 5.0) * 5.0;
	double distance = std::abs(bar.close - rounded) / bar.close;
	return distance < _entryThreshold;
}
bool StraddleStrategy::shouldExit(const OHLCV& bar) {
	if (!_inPosition) return false;
	return _daysHeld >= _daysToHold;
}
std::vector<Option> StraddleStrategy::buildPosition(const OHLCV& bar) {
	_inPosition = true;
	_daysHeld = 0;

	double strike = std::round(bar.close / 5.0) * 5.0;
	double expiry = _daysToHold / 252.0;

	double sigma = 0.25;
	double r = 0.05;
	double q = 0.0;

	double callPremium = EuropeanOption::Call(bar.close, strike, r, sigma, expiry, q);
	double putPremium = EuropeanOption::Put(bar.close, strike, r, sigma, expiry, q);

	Option call;
	call.type = "call";
	call.strike = strike;
	call.expiry = expiry;
	call.premium = callPremium;
	call.quantity=1;

	Option put;
	put.type = "put";
	put.strike = strike;
	put.expiry = expiry;
	put.premium = putPremium;
	put.quantity = 1;

	return { call,put };
}
void StraddleStrategy::onBar(const OHLCV& bar) {
	if (_inPosition) _daysHeld++;
}
void StraddleStrategy::reset() {
	_inPosition = false;
	_daysHeld = 0;
}