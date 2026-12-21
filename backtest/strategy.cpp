#include "strategy.h"

Decision BuyAndHold::decide(const std::vector<Price>& prices) const
{
	if (prices.size() == 1)
	{
		return Decision::buy;
	}
	return Decision::hold;
}

Decision MovingAverageCrossover::decide(const std::vector<Price>& prices) const
{
	if (prices.size() < m_longPeriod)
	{
		return Decision::hold;
	}

	double shortSum{};
	for (std::size_t i{ prices.size() - m_shortPeriod}; i < prices.size(); ++i)
	{
		shortSum += prices[i].closingPrice;
	}

	double longSum{};
	for (std::size_t i{ prices.size() - m_longPeriod }; i < prices.size(); ++i)
	{
		longSum += prices[i].closingPrice;
	}

	double shortAverage{ shortSum / m_shortPeriod };
	double longAverage{ longSum / m_longPeriod };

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