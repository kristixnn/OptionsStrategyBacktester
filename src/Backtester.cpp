#include "Backtester.h"
#include "StraddleStrategy.h"
#include <vector>
#include <iostream>
Backtester::Backtester(const std::vector<OHLCV>& data, Strategy& strategy)
	:_data(data), _strategy(strategy){

}
void Backtester::run() {
	bool inPosition = false;
	//int entries = 0, exits = 0;
	//not OHLCV, because its the type name, the loop variable needs another name in this case "bar"
	for (const auto& bar:_data)
	{
		if (inPosition) {
			_strategy.onBar(bar);

			if (_strategy.shouldExit(bar)) {
				_portfolio.exit(bar);
				_strategy.reset();
				inPosition = false;
				//exits++;
				//std::cout << "exit on " << bar.date << "\n";
			}
		}
		else {
			if (_strategy.shouldEnter(bar))
			{
				auto position = _strategy.buildPosition(bar);
				_portfolio.enter(position, bar);
				inPosition = true;
				//entries++;
				//std::cout << "entry on " << bar.date << " close: " << bar.close << "\n";
				
			}
		}
	}
	//std::cout << "entries: " << entries << " exits: " << exits << "\n";
}
const Portfolio& Backtester::portfolio() const {
	return _portfolio;
}