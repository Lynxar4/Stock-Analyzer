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

namespace
{
	struct BacktestResult
	{
		std::string strategyName{};
		std::vector<double> dailyValues{};
		int winningTrades{};
		int completedTrades{};
	};

	BacktestResult runStrategy(Strategy& strategy, const std::vector<Price>& prices)
	{
		Portfolio portfolio{};
		Decision decision{};
		std::vector<double> dailyValues{};
		double buyPrice{};
		int winningTrades{};
		int completedTrades{};
		
		dailyValues.push_back(portfolio.getBalance()); // Portfolio starts with $1000 for index 0
		for (std::size_t i{ 0 }; i < prices.size(); ++i)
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

		return { strategy.getName(), dailyValues, winningTrades, completedTrades };
	}

	double maxDrawdown(const std::vector<double>& values)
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
		std::cout << stock << " results with strategy " << results.strategyName << "\n";
		std::cout << "Final portfolio value: " << '$' << results.dailyValues.back() << '\n';
		printMetric("Max drawdown", maxDrawdown(results.dailyValues), true);
		printMetric("CAGR", getCAGR(results.dailyValues) * 100, true);
		printMetric("Sharpe ratio", getSharpeRatio(results.dailyValues), false);
		printMetric("Win rate", getWinRate(results), true);
		std::cout << '\n';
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
		std::optional<std::vector<Price>> dailyPrices{price::loadPrices(backTestFolder + fileName + ".csv")};
		if (!dailyPrices)
		{
			return;
		}
		const std::vector<Price>& prices{ *dailyPrices };

		// Strategies
		BuyAndHold buyAndHold{};
		MovingAverageCrossover movingAverageCrossover{};

		BacktestResult results1{ runStrategy(buyAndHold, prices) };
		BacktestResult results2{ runStrategy(movingAverageCrossover, prices) };

		std::transform(fileName.begin(), fileName.end(), fileName.begin(),
			[](unsigned char c) {return std::toupper(c); });

		printResults(results1, fileName);
		printResults(results2, fileName);
	}
}