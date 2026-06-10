#pragma once
#include <vector>
#include "OHLCV.h"
#include "Option.h"
class Strategy {
public:
	virtual ~Strategy() = default;
	virtual bool shouldEnter(const OHLCV& bar)=0;
	virtual bool shouldExit(const OHLCV& bar)=0;
	virtual std::vector<Option> buildPosition(const OHLCV& bar) = 0;
	virtual void onBar(const OHLCV& bar)=0;
	virtual void reset() = 0;
};

