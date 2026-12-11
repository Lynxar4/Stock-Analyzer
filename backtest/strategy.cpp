#include "strategy.h"

Decision BuyAndHold::decide(const std::vector<Price>& prices) 
{
	if (prices.size() == 1)
	{
		return Decision::buy;
	}
	return Decision::hold;
}

Decision MovingAverageCrossover::decide(const std::vector<Price>& prices)
{
	constexpr int shortLimit{20};
	constexpr int longLimit{50};

	if (prices.size() < longLimit)
	{
		return Decision::hold;
	}

	double shortSum{};
	for (std::size_t i{ prices.size() - shortLimit}; i < prices.size(); ++i)
	{
		shortSum += prices[i].closingPrice;
	}

	double longSum{};
	for (std::size_t i{ prices.size() - longLimit }; i < prices.size(); ++i)
	{
		longSum += prices[i].closingPrice;
	}

	double shortAverage{ shortSum / shortLimit };
	double longAverage{ longSum / longLimit };

	if (shortAverage > longAverage)
	{
		return Decision::buy;
	}
	else if (shortAverage < longAverage)
	{
		return Decision::sell;
	}
	else
	{
		return Decision::hold;
	}
}