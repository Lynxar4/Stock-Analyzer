#include "portfolio.h"
#include <iostream>

void Portfolio::buy(double amount, const Price& price)
{
	if (amount > m_balance)
	{
		std::cout << "The amount you put in exceeds your balance.\n";
		return;
	}
	if (price.closingPrice <= 0)
	{
		std::cout << "Could not buy the share because it was 0 or negative.\n";
		return;
	}
	if (amount < price.closingPrice)
	{
		std::cout << "The amount was not enough to buy 1 share.\n";
		return;
	}
	int shareAmount{static_cast<int>(amount / price.closingPrice)};
	double totalCost{ shareAmount * price.closingPrice };

	m_shares += shareAmount;
	m_balance -= totalCost;
}

void Portfolio::buyWhole(int shareAmount, const Price& price)
{
	if (shareAmount <= 0)
	{
		std::cout << "You can't buy 0 or a negative amount of shares.\n";
		return;
	}
	double totalCost{ shareAmount * price.closingPrice };
	if (totalCost > m_balance)
	{
		std::cout << "You don't have enough to buy that many shares.\n";
		std::cout << "Total price: " << totalCost << '\n';
		return;
	}

	m_balance -= totalCost;
	m_shares += shareAmount;
}

void Portfolio::sell(int shareAmount, const Price& price)
{
	if (shareAmount < 0)
	{
		std::cout << "You can't sell a negative amount.\n";
		return;
	}
	if (shareAmount > m_shares)
	{
		std::cout << "You can't sell more shares than you have.\n";
		return;
	}

	double sellValue{ shareAmount * price.closingPrice };
	m_balance += sellValue;
	m_shares -= shareAmount;
}

double Portfolio::value(const Price& price) const
{
	return m_balance + price.closingPrice * m_shares;
}

void Portfolio::printBalance() const
{
	std::cout << "Balance: " << m_balance << '\n';
	std::cout << "Shares: " << m_shares << "\n\n";
}