#pragma once
#include "config.h"
#include <string>

struct Stock
{
	std::string symbol{};
	double price{};

	// Growth 
	double revenueGrowth3Y{config::kMissing};
	double epsGrowth3Y{config::kMissing};

	// Profitability 
	double grossMarginTTM{config::kMissing};
	double operatingMarginTTM{ config::kMissing };
	double roeTTM{ config::kMissing };
	double roicTTM{ config::kMissing };

	// Valuation 
	double peTTM{ config::kMissing };
	double pegTTM{ config::kMissing };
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