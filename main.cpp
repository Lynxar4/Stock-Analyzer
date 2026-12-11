#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <optional>
#include <limits>
#include <cmath>
#include <fstream>
#include <filesystem>
#include "watchlist.h"
#include "backtest/backtest.h"

constexpr bool debug{ false };

void printStock(const Stock& s) 
{
	std::cout << "Symbol: " << s.symbol << '\n';
	std::cout << "Price: $" << s.price << '\n';
	std::cout << "Growth (3Y):\n";
	std::cout << " Revenue: " << s.revenueGrowth3Y << "%\n";
	std::cout << " EPS: " << s.epsGrowth3Y << "%\n";
	std::cout << "Profitability (TTM):\n";
	std::cout << " Gross margin: " << s.grossMarginTTM << "%\n";
	std::cout << " Operating margin: " << s.operatingMarginTTM << "%\n";
	std::cout << " ROE: " << s.roeTTM << "%\n";
	std::cout << " ROIC: " << s.roicTTM << "%\n";
	std::cout << "Valuation (TTM):\n";
	std::cout << " P/E: " << s.peTTM << '\n';
	std::cout << " PEG: " << s.pegTTM << '\n';
	std::cout << '\n';
}

std::string getSymbol()
{
	std::cout << "Enter a stock symbol: ";
	std::string symbol{};
	std::getline(std::cin >> std::ws, symbol);
	return symbol;
}

std::optional<std::string> getApiKey()
{
	const char* apiKey{ std::getenv("FINNHUB_API_KEY") };
	if (!apiKey)
	{
		std::cout << "API key could not be found";
		return std::nullopt;
	}
	
	return std::string{ apiKey };
}

void printMetric(double score)
{
	if (std::isnan(score))
	{
		std::cout << "N/A";
	}
	else
	{
		std::cout << score;
	}
	std::cout << '\n';
}

void printScores(const std::vector<StockScore>& scores)
{
	for (const auto& e : scores)
	{
		if (debug)
		{
			std::cout << e.symbol << " Growth Score: ";
			printMetric(e.gScore);
			std::cout << e.symbol << " Profitability Score: ";
			printMetric(e.pScore);
			std::cout << e.symbol << " Valuation Score: ";
			printMetric(e.vScore);
		}
		std::cout << e.symbol << " Final Score Percentile: ";
		printMetric(e.finalScore);
		std::cout << e.symbol << " Final Z score: ";
		printMetric(e.finalZScore);
		std::cout << '\n';
	}
}

int getValidChoice()
{
	int num{};
	while (true)
	{
		std::cin >> num;
		if (!std::cin)
		{
			std::cout << "That was not a valid input.\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear extraneous input in the stream
		return num;
	}
}

void manualStockLoop(Watchlist& watchlist, const std::string& apiKey)
{
	std::cout << "Enter stock symbols, -1 to rank them.\n";
	while (true)
	{
		std::string symbol{ getSymbol() };
		if (symbol == "-1")
		{
			break;
		}
		watchlist.addStock(symbol, apiKey);
	}
}

void insertStocksFromFile(Watchlist& watchlist, const std::string& apiKey)
{
	std::cout << "Type the file name: ";
	std::string input{};
	std::getline(std::cin >> std::ws, input);
	std::ifstream inf{ input + ".txt" };
	if (!inf)
	{
		std::cerr << "Couldn't open the file " << input << " for reading.\n";
		return;
	}

	std::string strInput{};
	while (inf >> strInput)
	{
		watchlist.addStock(strInput, apiKey);
	}
	std::cout << '\n';
}

void saveFile(const Watchlist& watchlist)
{
	std::cout << "Enter the name of the file: ";
	std::string fileName{};
	std::getline(std::cin >> std::ws, fileName);
	std::ofstream file{fileName + ".txt" };
	if (!file)
	{
		std::cerr << "The file could not be opened for writing.\n";
		return;
	}
	for (const auto& stock : watchlist.getStocks())
	{
		file << stock.symbol << " ";
	}
	std::string path{ std::filesystem::absolute(fileName).string() };
	std::cout << "File saved successfully to " << path << '\n';
}

int main()
{
	Watchlist watchlist{};

	std::optional<std::string> apiKey{ getApiKey() };
	if (!apiKey)
	{
		return 1;
	}

	std::cout << "Welcome to stock analyzer, do you want to input stocks manually or insert a file?\n";
	std::cout << "1: Type manually\n";
	std::cout << "2: Insert a file\n";
	std::cout << "3: Run the backtester\n";
	int choice{getValidChoice()};

	switch (choice)
	{
	case 1:
		manualStockLoop(watchlist, *apiKey);
		break;
	case 2:  
		insertStocksFromFile(watchlist, *apiKey);
		break;
	case 3:
		backtest::runBacktester();
		return 0;
	default:
		std::cout << "That was not a valid choice.\n";
		return 1;
	}

	if (watchlist.empty())
	{
		std::cout << "You didn't enter any stocks. Ending program now.\n";
		return 0;
	}

	for (const auto& stock : watchlist.getStocks())
	{
		printStock(stock);
	}

	std::vector<StockScore> scores{ watchlist.getRanking() };
	printScores(scores);

	if (choice == 1)
	{
		std::cout << "Do you want to save your list to a file?\n1. Yes\n2. No\n";
		int num{ getValidChoice() };
		if (num == 1)
			saveFile(watchlist);
	}

	return 0;
}