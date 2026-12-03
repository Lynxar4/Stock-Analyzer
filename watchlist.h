#pragma once
#include "stock.h"
#include <string>
#include <string_view>
#include <vector>

class Watchlist
{
public:
	void addStock(const std::string& symbol, const std::string& apiKey);
	std::vector<StockScore> getRanking() const;
	const std::vector<Stock>& getStocks() const;
	bool empty() const;

private:
	std::vector<Stock> stocks{};
	bool isDuplicate(std::string_view symbol) const;
};