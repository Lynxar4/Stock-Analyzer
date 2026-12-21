#pragma once
#include "price.h"
#include <vector>
#include <string>
#include <string_view>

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

	virtual Decision decide(const std::vector<Price>& prices) = 0;
	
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

	Decision decide(const std::vector<Price>& prices) override;
};

class MovingAverageCrossover : public Strategy
{
public:
	MovingAverageCrossover()
		: Strategy("moving average crossover")
	{}

	Decision decide(const std::vector<Price>& prices) override;
};