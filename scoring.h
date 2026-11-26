#pragma once
#include "stock.h"
#include <vector>

namespace scoring
{
	double growthScore(const Stock& stock, const std::vector<Stock>& stocks);
	double profitabilityScore(const Stock& stock, const std::vector<Stock>& stocks);
	double valuationScore(const Stock& stock, const std::vector<Stock>& stocks);
	double getTotalScore(double gScore, double pScore, double vScore);
	double zScoreGrowthAverage(const Stock& stock, const std::vector<Stock>& stocks);
	double zScoreProfitabilityAverage(const Stock& stock, const std::vector<Stock>& stocks);
	double zScoreValuationAverage(const Stock& stock, const std::vector<Stock>& stocks);
	double getfinalZScore(double zGrowthAverage, double zProfitabilityAverage, double zValuationAverage);
}