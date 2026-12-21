#include "watchlist.h"
#include "finnhub.h"
#include "scoring.h"
#include <algorithm>
#include <string>
#include <string_view>
#include <iostream>
#include <optional>
#include <cmath>
#include <vector>

namespace
{
	std::string toUpper(std::string string)
	{
		std::transform(string.begin(), string.end(), string.begin(),
			[](unsigned char c) {return std::toupper(c); });
		return string;
	}
}

void Watchlist::addStock(const std::string& symbol, const std::string& apiKey)
{
	std::string upperSymbol{ toUpper(symbol) };
	if (isDuplicate(upperSymbol))
	{
		std::cout << upperSymbol << " is a duplicate symbol.\n";
		return;
	}

	std::optional<Stock> stock{ getStock(upperSymbol, apiKey) };
	if (!stock)
		return;

	stocks.push_back(*stock);
}

bool Watchlist::isDuplicate(std::string_view symbol) const
{
	return std::any_of(stocks.begin(), stocks.end(),
		[symbol](const Stock& s)
		{
			return s.symbol == symbol;
		});
}

std::vector<StockScore> Watchlist::getRanking() const
{
	std::vector<StockScore> scores{};
	for (const auto& s : stocks)
	{
		const double gScore{ scoring::growthScore(s, stocks) };
		const double pScore{ scoring::profitabilityScore(s, stocks) };
		const double vScore{ scoring::valuationScore(s, stocks) };
		const double finalScore{ scoring::getTotalScore(gScore, pScore, vScore) };

		const double zGrowthAverage{ scoring::zScoreGrowthAverage(s, stocks) };
		const double zProfitabilityAverage{ scoring::zScoreProfitabilityAverage(s, stocks) };
		const double zValuationAverage{ scoring::zScoreValuationAverage(s, stocks) };
		const double finalZScore{ scoring::getfinalZScore(zGrowthAverage, zProfitabilityAverage, zValuationAverage) };

		scores.push_back({ s.symbol, gScore, pScore, vScore, finalScore, finalZScore });
	}

	// returns an iterator to the first element of the NaN group or scores.end() if no score is NaN
	auto it = std::partition(scores.begin(), scores.end(),
		[](const StockScore& score)
		{
			return !std::isnan(score.finalScore); 
		}
	);

	std::sort(scores.begin(), it,
		  [](const StockScore& a, const StockScore& b)
		{
			return a.finalScore > b.finalScore;
		});

	return scores;
}

const std::vector<Stock>& Watchlist::getStocks() const
{
	return stocks;
}

bool Watchlist::empty() const
{
	return stocks.size() == 0;
}