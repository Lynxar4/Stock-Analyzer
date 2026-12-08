#include "backtest.h"
#include "price.h"
#include <iostream>
#include <optional>
#include <vector>

namespace backtest
{
	void runBacktester()
	{
		std::optional<std::vector<Price>> nvidiaPrices{price::loadPrices("C:/C++ Projects/Stock calculator/backtest/HistoricalData_1796687384273.csv")};
		if (!nvidiaPrices)
		{
			return;
		}
		std::cout << "Success.\n";
		std::cout << "Row count: " << nvidiaPrices->size() << '\n';
		std::cout << "First entry: " << nvidiaPrices->front().date << " " << nvidiaPrices->front().closingPrice << '\n';
		std::cout << "Last entry: " << nvidiaPrices->back().date << " " << nvidiaPrices->back().closingPrice << '\n';

	}
}