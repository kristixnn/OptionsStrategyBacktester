#pragma once
#include <vector>
#include "OHLCV.h"
#include "Strategy.h"

//without ": public" it defaults to private -> Strategy's methods public methods become private
class StraddleStrategy : public Strategy {
public:
	explicit StraddleStrategy(int daysToHold = 5, double entryThreshold = 0.05);

	//overrides from Strategy
	bool shouldEnter(const OHLCV& bar) override;
	bool shouldExit(const OHLCV& bar) override;
	std::vector<Option> buildPosition(const OHLCV& bar) override;
	void onBar(const OHLCV& bar);

private:
	void reset() override;

	int _daysToHold;
	double _entryThreshold;
	int _daysHeld = 0;
	bool _inPosition = false;
};


