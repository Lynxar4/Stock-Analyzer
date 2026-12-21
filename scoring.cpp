#include "scoring.h"
#include "config.h"
#include <cmath>
#include <vector>

namespace
{
	constexpr double growthWeight{ 0.4 };
	constexpr double profitabilityWeight{ 0.3 };
	constexpr double valuationWeight{ 0.3 };

	constexpr int growthMinimumMetrics{ 1 };
	constexpr int protfitabilityMinimumMetrics{ 3 };
	constexpr int valuationMinimumMetrics{ 1 };

	constexpr bool isValidWeights()
	{
		double distance{ 1 - (growthWeight + profitabilityWeight + valuationWeight) };
		return distance < 0 ? -distance < 1e-9 : distance < 1e-9;
	}

	static_assert(isValidWeights());

	double getPercentileForMetric(const Stock& stock, const std::vector<Stock>& stocks, double Stock::* metric, bool higherIsBetter)
	{
		double beaten{};
		double counter{};
		for (std::size_t i{ 0 }; i < stocks.size(); ++i)
		{
			if (std::isnan(stocks[i].*metric) || std::isnan(stock.*metric))
			{
				continue;
			}
			if (stock.symbol == stocks[i].symbol)
			{
				continue;
			}

			if (higherIsBetter)
			{
				if (stock.*metric > stocks[i].*metric)
				{
					++beaten;
				}
			}
			else
			{
				if (stock.*metric < stocks[i].*metric)
				{
					++beaten;
				}
			}
			++counter;
		}

		if (counter == 0)
		{
			return config::kMissing;
		}

		return (beaten / counter * 100);
	}

	double getAverage(const std::vector<double>& values, int minimumValue)
	{
		double sum{};
		double count{};
		for (const auto& e : values)
		{
			if (std::isnan(e))
			{
				continue;
			}
			sum += e;
			++count;
		}
		if (count < minimumValue)
		{
			return config::kMissing;
		}
		return sum / count;
	}

	double getMean(const std::vector<Stock>& stocks, double Stock::* metric)
	{
		double total{};
		double count{};
		for (const auto& e : stocks)
		{
			if (std::isnan(e.*metric))
			{
				continue;
			}
			++count;
			total += e.*metric;
		}

		if (count == 0)
		{
			return config::kMissing;
		}

		return total / count;
	}

	double getStandardDeviation(const std::vector<Stock>& stocks, double Stock::* metric, double mean)
	{
		double total{};
		int count{};
		for (const auto& e : stocks)
		{
			double deviation{ e.*metric - mean };
			if (std::isnan(e.*metric))
			{
				continue;
			}
			++count;
			double squaredDeviation{ deviation * deviation };
			total += squaredDeviation;
		}
		if (count == 0)
		{
			return config::kMissing;
		}
		double variance{ total / count };
		return std::sqrt(variance);
	}

	double getZScore(const Stock& stock, double Stock::* metric, double mean, double standardDeviation)
	{
		if (standardDeviation < 1e-9 || std::isnan(standardDeviation) || std::isnan(stock.*metric))
		{
			return config::kMissing;
		}
		return (stock.*metric - mean) / standardDeviation;
	}

	double getZScoreForMetric(const Stock& stock, const std::vector<Stock>& stocks, double Stock::* metric)
	{
		double mean{ getMean(stocks, metric) };
		double standardDeviation{ getStandardDeviation(stocks, metric, mean) };
		double zScore{ getZScore(stock, metric, mean, standardDeviation) };
		return zScore;
	}
}

namespace scoring
{
	double growthScore(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double revenueGrowthPercentile{ getPercentileForMetric(stock, stocks, &Stock::revenueGrowth3Y, true) };
		double epsGrowthPercentile{ getPercentileForMetric(stock, stocks, &Stock::epsGrowth3Y, true) };
		return getAverage({ revenueGrowthPercentile, epsGrowthPercentile }, growthMinimumMetrics);
	}

	double profitabilityScore(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double grossMarginPercentile{ getPercentileForMetric(stock, stocks, &Stock::grossMarginTTM, true) };
		double operatingMarginPercentile{ getPercentileForMetric(stock, stocks, &Stock::operatingMarginTTM, true) };
		double roePercentile{ getPercentileForMetric(stock, stocks, &Stock::roeTTM, true) };
		double roicPercentile{ getPercentileForMetric(stock, stocks, &Stock::roicTTM, true) };
		return getAverage({ grossMarginPercentile, operatingMarginPercentile, roePercentile, roicPercentile }, protfitabilityMinimumMetrics);
	}

	double valuationScore(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double pePercentile{ getPercentileForMetric(stock, stocks, &Stock::peTTM, false) };
		double pegPercentile{ getPercentileForMetric(stock, stocks, &Stock::pegTTM, false) };
		return getAverage({ pePercentile, pegPercentile }, valuationMinimumMetrics);
	}

	double getTotalScore(double gScore, double pScore, double vScore)
	{
		if (std::isnan(gScore) || std::isnan(pScore) || std::isnan(vScore))
		{
			return config::kMissing;
		}
		return gScore * growthWeight + pScore * profitabilityWeight + vScore * valuationWeight;
	}

	double zScoreGrowthAverage(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double revenueGrowthZ{ getZScoreForMetric(stock, stocks, &Stock::revenueGrowth3Y) };
		double epsGrowthZ{ getZScoreForMetric(stock, stocks, &Stock::epsGrowth3Y) };
		return getAverage({ revenueGrowthZ, epsGrowthZ }, growthMinimumMetrics);
	}

	double zScoreProfitabilityAverage(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double grossMarginZ{ getZScoreForMetric(stock, stocks, &Stock::grossMarginTTM) };
		double operatingMarginZ{ getZScoreForMetric(stock, stocks, &Stock::operatingMarginTTM) };
		double roeZ{ getZScoreForMetric(stock, stocks, &Stock::roeTTM) };
		double roicZ{ getZScoreForMetric(stock, stocks, &Stock::roicTTM) };
		return getAverage({ grossMarginZ, operatingMarginZ, roeZ, roicZ }, protfitabilityMinimumMetrics);
	}

	double zScoreValuationAverage(const Stock& stock, const std::vector<Stock>& stocks)
	{
		double peZ{ getZScoreForMetric(stock, stocks, &Stock::peTTM) * -1 };
		double pegZ{ getZScoreForMetric(stock, stocks, &Stock::pegTTM) * -1 };
		return getAverage({ peZ, pegZ }, valuationMinimumMetrics);
	}

	double getfinalZScore(double zGrowthAverage, double zProfitabilityAverage, double zValuationAverage)
	{
		if (std::isnan(zGrowthAverage) || std::isnan(zProfitabilityAverage) || std::isnan(zValuationAverage))
		{
			return config::kMissing;
		}
		return zGrowthAverage * growthWeight + zProfitabilityAverage * profitabilityWeight + zValuationAverage * valuationWeight;
	}
}
