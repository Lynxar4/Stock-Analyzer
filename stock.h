#pragma once
#include <string>
#include <limits>

constexpr double kMissing{ std::numeric_limits<double>::quiet_NaN() };

struct Stock
{
	std::string symbol{};
	double price{};

	// Growth 
	double revenueGrowth3Y{};
	double epsGrowth3Y{};

	// Profitability 
	double grossMarginTTM{};
	double operatingMarginTTM{};
	double roeTTM{};
	double roicTTM{};

	// Valuation 
	double peTTM{};
	double pegTTM{};
};

struct StockScore
{
	std::string symbol{};
	double gScore{};
	double pScore{};
	double vScore{};
	double finalScore{};
	double finalZScore{};
};