#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <optional>
#include <limits>
#include <cmath>
#include <fstream>
#include "scoring.h"
#include "stock.h"
#include "finnhub.h"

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

std::string toUpper(std::string_view string)
{
	std::string result{ string };
	std::transform(result.begin(), result.end(), result.begin(),
		[](unsigned char c) {return std::toupper(c); });
	return result;
}

std::string getSymbol()
{
	std::cout << "Enter a stock symbol: ";
	std::string symbol{};
	std::getline(std::cin >> std::ws, symbol);
	return toUpper(symbol);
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

bool isDuplicate(const std::vector<Stock>& stocks, std::string_view symbol)
{
	return std::any_of(stocks.begin(), stocks.end(),
		[symbol](const Stock& s)
		{
			return s.symbol == symbol;
		});
}

void displayRanking(const std::vector<Stock>& stocks)
{
	std::cout << '\n';
	for (const auto& e : stocks)
	{
		printStock(e);
	}
	std::cout << '\n';
	std::vector<StockScore> scores{};
	for (const auto& s : stocks)
	{
		const double gScore{ scoring::growthScore(s, stocks) };
		const double pScore{ scoring::profitabilityScore(s, stocks) };
		const double vScore{ scoring::valuationScore(s, stocks) };
		const double finalScore{ scoring::getTotalScore(gScore, pScore, vScore) };

		const double zGrowthAverage{ scoring::zScoreGrowthAverage(s, stocks) };
		const double zProfitabilityAverage{ scoring::zScoreProfitabilityAverage(s, stocks) };
		const double zValuationAverage{ scoring::zScoreValuationAverage(s, stocks) };
		const double finalZScore{ scoring::getfinalZScore(zGrowthAverage, zProfitabilityAverage, zValuationAverage) };

		scores.push_back({ s.symbol, gScore, pScore, vScore, finalScore, finalZScore });
	}

	auto it = std::partition(scores.begin(), scores.end(),
		[](const StockScore& score)
		{
			return !std::isnan(score.finalScore);
		}
	);

	std::sort(scores.begin(), it,
		[](const StockScore& a, const StockScore& b)
		{
			return a.finalScore > b.finalScore;
		});

	printScores(scores);
}

void manualStockLoop(std::vector<Stock>& stocks, const std::string& apiKey)
{
	while (true)
	{
		std::string symbol{ getSymbol() };
		if (isDuplicate(stocks, symbol))
		{
			std::cout << "You already entered this stock.\n\n";
			continue;
		}
		if (symbol == "-1")
		{
			break;
		}
		std::optional<Stock> stock{ getStock(symbol, apiKey) };
		if (!stock)
		{
			continue;
		}
		stocks.push_back(*stock);
	}
}

void insertStocksFromFile(std::vector<Stock>& stocks, const std::string& apiKey)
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
		strInput = toUpper(strInput);
		if (isDuplicate(stocks, strInput))
		{
			std::cout << "Skipping duplicate: " << strInput << '\n';
			continue;
		}
		std::optional<Stock> stock{ getStock(strInput, apiKey) };
		if (!stock)
		{
			continue;
		}
		stocks.push_back(*stock);
	}
	std::cout << '\n';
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

int main()
{
	std::vector<Stock> stocks{};																																																

	auto apiKey{ getApiKey() };
	if (!apiKey)
	{
		return 1;
	}

	std::cout << "Welcome to stock analyzer, do you want to input stocks manually or insert a file?\n";
	std::cout << "1: Type manually\n";
	std::cout << "2: Insert a file\n";
	int choice{getValidChoice()};
	switch (choice)
	{
	case 1:
		manualStockLoop(stocks, *apiKey);
		break;
	case 2:
		insertStocksFromFile(stocks, *apiKey);
		break;
	default:
		std::cout << "That was not a valid choice.\n";
		return 1;
	}

	if (stocks.empty())
	{
		std::cout << "You didn't enter any stocks. Ending program now.\n";
		return 0;
	}

	displayRanking(stocks);

	return 0;
}