#include "OHLCV.h"
#include <fstream>
#include <iostream>
//#include <iomanip>
#include <sstream>
//#include <ctime>

std::vector<std::string> OHLCVParser::splitCSV(const std::string& line) {
	std::vector<std::string> tokens;
	std::istringstream ss(line);
	std::string token;
	while (std::getline(ss, token, ','))
	{
		tokens.push_back(token);
	}
	return tokens;
}

OHLCV OHLCVParser::parseBar(const std::string& line, const std::vector<std::string>& headers) {
	OHLCV bar = {};
	auto tokens = splitCSV(line);
	if (tokens.size()!=headers.size())
	{
		return bar;
	}
	for (int i = 0; i < (int)headers.size(); i++)
	{
		const std::string& h = headers[i];
		try {
			//date is a string here -> just  tokens[i]
			if (h == "date")	bar.date = tokens[i];
			//ohlcv are either double/long long ->std::stod(tokens[i])
			if (h == "open")	bar.open = std::stod(tokens[i]);
			if (h == "high")	bar.high = std::stod(tokens[i]);
			if (h == "low")		bar.low = std::stod(tokens[i]);
			if (h == "close")	bar.close = std::stod(tokens[i]);
			if (h == "volume")	bar.volume = std::stod(tokens[i]);
		}
		catch(...){

		}
	}
	return bar;


}
bool OHLCVParser::shouldSkip(const OHLCV& bar) {
	//every skip condition
	if (bar.open <= 0 || bar.close <= 0) return true;
	if (bar.high <= 0 || bar.low <= 0) return true;
	if (bar.volume <= 0) return true;
	//needs to return false so it actually returns data
	return false;
}
std::vector<OHLCV> OHLCVParser::load(const std::string& filepath) {
	std::ifstream file(filepath);
	if (!file.is_open())
	{
		std::cerr << "OHLCVParser cannot open: " << filepath << "\n";
		return {};
	}
	std::string headerLine;
	std::getline(file, headerLine);
	auto headers = splitCSV(headerLine);

	std::vector<OHLCV> bars;
	std::string line;
	int skipped = 0;
	while (std::getline(file,line))
	{
		if (line.empty()) continue;
		OHLCV bar = parseBar(line, headers);
		if (shouldSkip(bar)) { skipped++; continue; }
		bars.push_back(bar);
	}
	std::cout << "OHLCVParser: loaded " << bars.size() << " bars, skipped " << skipped << "\n";
	return bars;
}
