#pragma once
#include "price.h"

class Portfolio
{
public:
	Portfolio()
		: m_balance{ 1000 }, m_shares{0}
	{}

	void buy(double amount, const Price& price);
	void buyWhole(int shareAmount, const Price& price);
	void sell(int shareAmount, const Price& price);
	void printBalance() const;
	double value(const Price& price) const;

	double getBalance() const { return m_balance; }
	int getShares() const { return m_shares; }

private:
	double m_balance{};
	int m_shares{};
};