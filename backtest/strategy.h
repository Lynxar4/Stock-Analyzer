#pragma once
#include "price.h"
#include <vector>

enum class Decision
{
	buy,
	sell,
	hold
};


class Strategy
{
public:
	virtual Decision decide(const std::vector<Price>& prices) = 0;
	
	virtual ~Strategy() = default;
};

class BuyAndHold : public Strategy
{
public:
	Decision decide(const std::vector<Price>& prices) override;
};

class MovingAverageCrossover : public Strategy
{
public:
	Decision decide(const std::vector<Price>& prices) override;
};