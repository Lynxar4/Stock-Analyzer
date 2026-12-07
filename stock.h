#pragma once
#include <string>
#include <limits>

constexpr double kMissing{ std::numeric_limits<double>::quiet_NaN() };

struct Stock
{
	std::string symbol{};
	double price{};

	// Growth 
	double revenueGrowth3Y{kMissing};
	double epsGrowth3Y{kMissing};

	// Profitability 
	double grossMarginTTM{kMissing};
	double operatingMarginTTM{ kMissing };
	double roeTTM{ kMissing };
	double roicTTM{ kMissing };

	// Valuation 
	double peTTM{ kMissing };
	double pegTTM{ kMissing };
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