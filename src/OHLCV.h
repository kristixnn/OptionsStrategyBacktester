#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

struct OHLCV {
	std::string date;
	double open;
	double high;
	double low;
	double close;
	//double volume;- for volume it needs something that holds beyond larger integers -> long long
	long long volume;

};

class OHLCVParser {
public:
	static std::vector<OHLCV> load(const std::string& filepath);
private:
	static std::vector<std::string> splitCSV(const std::string& line);

	//shouldSkip() and parseRow() help load() when reading the data
	static bool shouldSkip(const OHLCV& bar);
	static OHLCV parseBar(const std::string& line, const std::vector<std::string>& headers);
	
};

