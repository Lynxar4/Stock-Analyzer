#pragma once
#include "price.h"
#include <vector>
#include <string>
#include <string_view>
#include <cassert>

enum class Decision
{
	buy,
	sell,
	hold
};


class Strategy
{
public:
	Strategy(std::string_view name)
		: m_strategyName{ name }
	{}

	virtual Decision decide(const std::vector<Price>& prices) const = 0;
	
	virtual ~Strategy() = default;

	const std::string& getName() const { return m_strategyName; }

private:
	std::string m_strategyName{};
};

class BuyAndHold : public Strategy
{
public:
	BuyAndHold()
		: Strategy("buy and hold")
	{}

	Decision decide(const std::vector<Price>& prices) const override;
};

class MovingAverageCrossover : public Strategy
{
public:
	MovingAverageCrossover(int shortPeriod = 20, int longPeriod = 50)
		: Strategy("moving average crossover " + std::to_string(shortPeriod) + "/" + std::to_string(longPeriod)), m_shortPeriod{ shortPeriod }, m_longPeriod{ longPeriod }
	{
		assert(shortPeriod < longPeriod);
	}

	Decision decide(const std::vector<Price>& prices) const override;

private:
	int m_shortPeriod{};
	int m_longPeriod{};
};