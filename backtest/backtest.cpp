#include "backtest.h"
#include "price.h"
#include "portfolio.h"
#include "strategy.h"
#include <iostream>
#include <optional>
#include <vector>

namespace
{
	std::vector<double> runStrategy(Strategy& strategy, const std::vector<Price>& prices)
	{
		Portfolio portfolio{};
		Decision decision{};
		std::vector<double> dailyValues{};

		for (std::size_t i{ 0 }; i < prices.size(); ++i)
		{
			std::vector<Price> seen(prices.begin(), prices.begin() + i + 1);
			decision = strategy.decide(seen);
			
			if (portfolio.getShares() == 0 && decision == Decision::buy)
			{
				portfolio.buy(portfolio.getBalance(), prices[i]);
			}
			else if (portfolio.getShares() > 0 && decision == Decision::sell)
			{
				portfolio.sell(portfolio.getShares(), prices[i]);
			}
			dailyValues.push_back(portfolio.value(prices[i]));
		}

		return dailyValues;
	}
}

namespace backtest
{
	void runBacktester()
	{
		std::optional<std::vector<Price>> nvidiaPrices{price::loadPrices("C:/C++ Projects/Stock calculator/backtest/HistoricalData_1796687384273.csv")};
		if (!nvidiaPrices)
		{
			return;
		}
		const std::vector<Price>& prices{ *nvidiaPrices };

		BuyAndHold buyAndHold{};
		MovingAverageCrossover movingAverageCrossover{};

		std::vector<double> values1{ runStrategy(buyAndHold, prices) };
		std::vector<double> values2{ runStrategy(movingAverageCrossover, prices) };
		
		std::cout << values1.front() << '\n';
		std::cout << values2.front() << '\n';

		std::cout << "Final portfolio value (buy and hold): " << values1.back() << '\n';
		std::cout << "Final portfolio value (moving average crossover) " << values2.back() << '\n';
	}
}