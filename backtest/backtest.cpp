#include "backtest.h"
#include "price.h"
#include "portfolio.h"
#include "strategy.h"
#include "../config.h"
#include <iostream>
#include <optional>
#include <vector>
#include <string_view>
#include <algorithm>
#include <cmath>
#include <utility>
#include <limits>

namespace
{
	struct BacktestResult
	{
		std::string strategyName{};
		std::string suppliedData{};
		std::vector<double> dailyValues{};
		int winningTrades{};
		int completedTrades{};
		double maxDrawdown{};
		double CAGR{};
		double sharpeRatio{};
		double winRate{};
	};

	double getMaxDrawdown(const std::vector<double>& values)
	{
		if (values.empty())
			return 0;

		double highestValue{};	
		double worstDropPercent{};
		
		for (const auto& price : values)
		{
			if (price > highestValue)
			{
				highestValue = price;
			}

			double difference{ highestValue - price};
			double percent{difference / highestValue * 100};
			if (percent > worstDropPercent)
			{
				worstDropPercent = percent;
			}
		}

		return worstDropPercent;
	}

	double getCAGR(const std::vector<double>& values)
	{
		if (values.size() < 2)
		{
			return config::kMissing;
		}

		double initial{ values.front() };
		double end{ values.back() };

		if (initial <= 0.0 || end <= 0.0)
		{
			return config::kMissing;
		}

		double periods{ static_cast<double>(values.size() - 1) / 252};
		return std::pow(end / initial, 1.0 / periods) - 1.0;
	}

	double getStandardDeviation(const std::vector<double>& values, double mean)
	{
		double total{};
		for (const auto& e : values)
		{
			double deviation{ e - mean };
			double squaredDeviation{ deviation * deviation };
			total += squaredDeviation;
		}
		double variance{ total / values.size() };
		return std::sqrt(variance);
	}

	double getSharpeRatio(const std::vector<double>& values)
	{
		std::vector<double> dailyReturns{};
		for (std::size_t i{ 1 }; i < values.size(); ++i)
		{
			dailyReturns.push_back(values[i] / values[i - 1] - 1);
		}
		double sum{};
		for (const auto& e : dailyReturns)
		{
			sum += e;
		}
		double mean{ sum / static_cast<double>(dailyReturns.size()) };
		double standardDeviation{ getStandardDeviation(dailyReturns, mean) };
		if (standardDeviation < 1e-9)
		{
			return config::kMissing;
		}
		double signalToNoiseRatio{ mean / standardDeviation };
		double sharpeRatioAnnual{ signalToNoiseRatio * std::sqrt(252) };
		return sharpeRatioAnnual;
	}

	double getWinRate(const BacktestResult& results)
	{
		if (results.completedTrades == 0)
		{
			return config::kMissing;
		}
		return static_cast<double>(results.winningTrades) / results.completedTrades * 100;
	}

	BacktestResult runStrategy(const Strategy& strategy, const std::string& data, const std::vector<Price>& prices, std::size_t start, std::size_t end)
	{
		Portfolio portfolio{};
		Decision decision{};
		std::vector<double> dailyValues{};
		double buyPrice{};
		int winningTrades{};
		int completedTrades{};

		dailyValues.push_back(portfolio.getBalance()); // Portfolio starts with $1000 for index 0
		for (std::size_t i{ start }; i < end; ++i)
		{
			std::vector<Price> seen(prices.begin(), prices.begin() + i + 1);
			decision = strategy.decide(seen);

			if (portfolio.getShares() == 0 && decision == Decision::buy)
			{
				portfolio.buy(portfolio.getBalance(), prices[i]);
				buyPrice = prices[i].closingPrice;
			}
			else if (portfolio.getShares() > 0 && decision == Decision::sell)
			{
				portfolio.sell(portfolio.getShares(), prices[i]);
				if (prices[i].closingPrice > buyPrice)
				{
					++winningTrades;
				}
				++completedTrades;
			}
			dailyValues.push_back(portfolio.value(prices[i]));
		}

		double maxDrawdown{ getMaxDrawdown(dailyValues) };
		double cagrPercent{ getCAGR(dailyValues) * 100 };
		double sharpeRatio{ getSharpeRatio(dailyValues) };
		double winRate{};
		completedTrades == 0 ? winRate = config::kMissing : winRate = static_cast<double>(winningTrades) / completedTrades * 100;

		return { strategy.getName(), data, dailyValues, winningTrades, completedTrades, maxDrawdown, cagrPercent, sharpeRatio, winRate };
	}

	void printMetric(std::string_view metric, double value, bool percentage)
	{
		if (std::isnan(value))
		{
			std::cout << metric << ": " << "NAN\n";
		}
		else
		{
			if (percentage)
				std::cout << metric << ": " << value << "%\n";
			else
				std::cout << metric << ": " << value << "\n";
		}
	}

	void printResults(const BacktestResult& results, std::string_view stock)
	{
		std::cout << stock << " results with strategy " << results.strategyName << " on " << results.suppliedData << " data.\n";
		std::cout << "Final portfolio value: " << '$' << results.dailyValues.back() << '\n';
		printMetric("Max drawdown", results.maxDrawdown, true);
		printMetric("CAGR", results.CAGR, true);
		printMetric("Sharpe ratio", results.sharpeRatio, false);
		printMetric("Win rate", results.winRate, true);
		std::cout << '\n';
	}

	// splits the training data and test data
	std::optional<std::size_t> getSplitIndex(const std::vector<Price>& prices, double percentage)
	{
		if (percentage < 0 || percentage > 100)
		{
			std::cerr << "Percentage can't be less than 0 or over 100.\n";
			return std::nullopt;
		}

		return static_cast<std::size_t>(percentage / 100 * prices.size());
	}

	std::pair<int, int> testMovingAverages(const std::vector<Price>& prices, std::size_t splitIndex)
	{
		std::vector<BacktestResult> results{};
		int bestShortPeriod{ 0 };
		int bestLongPeriod{ 0 };
		double bestRatio{-100};
		for (int i{ 5 }; i < 50; i += 5)
		{
			for (int j{ 15 }; j < 200; j += 10)
			{
				if (i >= j)
					continue;

				BacktestResult result{ runStrategy(MovingAverageCrossover{ i, j }, "training", prices, 0, splitIndex) };
				results.emplace_back(std::move(result));
				if (result.sharpeRatio > bestRatio)
				{
					bestRatio = result.sharpeRatio;
					bestShortPeriod = i;
					bestLongPeriod = j;
				}
			}
		}

		// This code is for printing the top 10 ratios
		if (config::debug) std::cerr << "Results vector size: " << results.size() << '\n';

		auto it = std::partition(results.begin(), results.end(),
			[](const BacktestResult& result)
			{
				return !std::isnan(result.sharpeRatio);
			}
		);

		std::sort(results.begin(), it, [](const BacktestResult& a, const BacktestResult& b) {
			return a.sharpeRatio > b.sharpeRatio;
			});

		for (int i{ 0 }; i < 10; ++i)
		{
			std::cout << results[i].strategyName << " Sharpe ratio: " << results[i].sharpeRatio << '\n';
		}

		std::cout << '\n';

		return { bestShortPeriod, bestLongPeriod };
	}

	void testOnTestData(const std::vector<Price>& prices, std::string_view stockName, std::size_t splitIndex, int bestShortPeriod, int bestLongPeriod)
	{
		BacktestResult bestMovingAVG{ runStrategy(MovingAverageCrossover{bestShortPeriod, bestLongPeriod}, "test", prices, splitIndex, prices.size()) }; 
		BacktestResult test2050{ runStrategy(MovingAverageCrossover{}, "test", prices, splitIndex, prices.size()) };
		BacktestResult testBuyAndHold{ runStrategy(BuyAndHold{}, "test", prices, splitIndex, prices.size()) };

		printResults(bestMovingAVG, stockName);
		printResults(test2050, stockName);
		printResults(testBuyAndHold, stockName);
	}
}

namespace backtest
{
	void runBacktester()
	{
		std::string backTestFolder{ config::backtestFolder };
		std::cout << "Enter the file name: ";
		std::string fileName{};
		std::getline(std::cin >> std::ws, fileName);
		std::optional<std::vector<Price>> priceHistory{price::loadPrices(backTestFolder + fileName + ".csv")};
		if (!priceHistory)
		{
			return;
		}
		const std::vector<Price>& prices{ *priceHistory };
		std::optional<std::size_t> splitIndex{ getSplitIndex(prices, config::trainingPercent) };
		if (!splitIndex)
		{
			return;
		}

		std::cout << "\nInitial portfolio value: $1000\n\n";

		// Strategies
		BuyAndHold buyAndHold{};
		MovingAverageCrossover movingAverageCrossover{};

		BacktestResult buyAndHoldTraining{ runStrategy(buyAndHold, "training", prices, 0, *splitIndex)};
		BacktestResult buyAndHoldTest{ runStrategy(buyAndHold, "test", prices, *splitIndex, prices.size()) };

		BacktestResult movingAverageCrossoverTraining{ runStrategy(movingAverageCrossover, "training", prices, 0, *splitIndex) };
		BacktestResult movingAverageCrossoverTest{ runStrategy(movingAverageCrossover, "test", prices, *splitIndex, prices.size()) };

		std::string stockName = fileName;
		std::ranges::transform(stockName, stockName.begin(),
			[](unsigned char c) { return std::toupper(c); });

		printResults(buyAndHoldTraining, stockName);
		printResults(movingAverageCrossoverTraining, stockName);
		printResults(buyAndHoldTest, stockName);
		printResults(movingAverageCrossoverTest, stockName);

		std::pair<int, int> bestMovingAverage{ testMovingAverages(prices, *splitIndex) };
		testOnTestData(prices, stockName, *splitIndex, bestMovingAverage.first, bestMovingAverage.second);
	}
}