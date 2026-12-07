#include "scoring.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

constexpr double relEpsilon{ 1e-8 };
constexpr double absEpsilon{ 1e-12 };

// Return true if the difference between a and b is within epsilon percent of the larger of a and b
bool approximatelyEqualRel(double a, double b)
{
	return (std::abs(a - b) <= (std::max(std::abs(a), std::abs(b)) * relEpsilon));
}

// Return true if the difference between a and b is less than or equal to absEpsilon, or within relEpsilon percent of the larger of a and b
bool approximatelyEqualAbsRel(double a, double b)
{
	// Check if the numbers are really close -- needed when comparing numbers near zero.
	if (std::abs(a - b) <= absEpsilon)
		return true;

	// Otherwise fall back to Knuth's algorithm
	return approximatelyEqualRel(a, b);
}

void testFunction(std::string_view test, double expectedVal, const Stock& stock, const std::vector<Stock>& stocks, double (*scoringFunction)(const Stock&, const std::vector<Stock>&))
{
	double actual{ scoringFunction(stock, stocks)};
	if (approximatelyEqualAbsRel(actual, expectedVal))
	{
		std::cout << test << " " << stock.symbol << " PASS\n";
		return;
	}
	std::cout << test << " " << stock.symbol << " FAILED. actual value: " << actual << '\n';
}

void isNan(std::string_view test, const Stock& stock, const std::vector<Stock>& stocks, double (*scoringFunction)(const Stock&, const std::vector<Stock>&))
{
	double actual{ scoringFunction(stock, stocks)};
	if (std::isnan(actual))
	{
		std::cout << test << " " << stock.symbol << " PASS\n";
		return;
	}
	std::cout << test << " " << stock.symbol << " FAILED. actual value: " << actual << '\n';
}

int main()
{

	Stock stock1{ .symbol = "GA", .revenueGrowth3Y = 10, .epsGrowth3Y = 10};
	Stock stock2{ .symbol = "GB", .revenueGrowth3Y = 20, .epsGrowth3Y = 20};
	Stock stock3{ .symbol = "GC", .revenueGrowth3Y = 30, .epsGrowth3Y = 30};
	Stock stock4{ .symbol = "GD", .revenueGrowth3Y = 30, .epsGrowth3Y = 30 };
	Stock stock5{ .symbol = "GE", .revenueGrowth3Y = 50 };
	std::vector<Stock> stocks{ stock1, stock2, stock3, stock4};
	std::vector<Stock> stocksWithNAN{ stock1, stock2, stock3, stock4, stock5 };

	testFunction("growth", 0, stock1, stocks, &scoring::growthScore);
	testFunction("growth", 100.0 / 3.0, stock2, stocks, &scoring::growthScore);
	testFunction("growth (tie)", 200.0 / 3.0, stock3, stocks, &scoring::growthScore);
	testFunction("growth (tie)", 200.0 / 3.0, stock4, stocks, &scoring::growthScore);

	testFunction("growth with nan stock", 0, stock1, stocksWithNAN, &scoring::growthScore);
	testFunction("growth with nan stock", (100.0 / 4.0 + 100.0 / 3.0) / 2, stock2, stocksWithNAN, &scoring::growthScore);
	testFunction("growth with nan stock", (200.0 / 4.0 + 200.0 / 3.0) / 2, stock3, stocksWithNAN, &scoring::growthScore);
	testFunction("growth with nan stock", (200.0 / 4.0 + 200.0 / 3.0) / 2, stock4, stocksWithNAN, &scoring::growthScore);
	isNan("growth missing 1 metric", stock5, stocksWithNAN, &scoring::growthScore);

	std::cout << '\n';

	Stock stock6{ .symbol = "PA", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 10 };
	Stock stock7{ .symbol = "PB", .grossMarginTTM = 20, .operatingMarginTTM = 20, .roeTTM = 20, .roicTTM = 20 };
	Stock stock8{ .symbol = "PC", .grossMarginTTM = 30, .operatingMarginTTM = 30, .roeTTM = 30, .roicTTM = 30 };
	Stock stock9{ .symbol = "PD", .grossMarginTTM = 40, .operatingMarginTTM = 40, .roeTTM = 40};
	Stock stock10{ .symbol = "PE", .grossMarginTTM = 50, .operatingMarginTTM = 50};
	std::vector<Stock> profitabilityStocks{ stock6, stock7, stock8 };
	std::vector<Stock> profitabilityStocksWithNAN{ stock6, stock7, stock8, stock9, stock10 };

	testFunction("profitability", 0, stock6, profitabilityStocks, &scoring::profitabilityScore);
	testFunction("profitability", 100.0 / 2.0, stock7, profitabilityStocks, &scoring::profitabilityScore);
	testFunction("profitability", 200.0 / 2.0, stock8, profitabilityStocks, &scoring::profitabilityScore);

	testFunction("profitability with nan stock", (300.0 / 4.0 + 300.0 / 4.0 + 300.0 / 3.0) / 3, stock9, profitabilityStocksWithNAN, &scoring::profitabilityScore);
	isNan("profitability missing 2 metrics", stock10, profitabilityStocksWithNAN, &scoring::profitabilityScore);

	Stock stock11{ .symbol = "PF", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 100 };
	Stock stock12{ .symbol = "PG", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 100, .roicTTM = 10 };
	Stock stock13{ .symbol = "PH", .grossMarginTTM = 10, .operatingMarginTTM = 100, .roeTTM = 10, .roicTTM = 10 };
	Stock stock14{ .symbol = "PI", .grossMarginTTM = 100, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 10 };
	std::vector<Stock> asymmetricStocks{ stock11, stock12, stock13, stock14 };

	std::cout << '\n';

	testFunction("profitability asymmetric", 100.0 / 4.0, stock11, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, stock12, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, stock13, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, stock14, asymmetricStocks, &scoring::profitabilityScore);

	std::cout << '\n';

	Stock stock15{ .symbol = "VA", .peTTM = 10, .pegTTM = 10 };
	Stock stock16{ .symbol = "VB", .peTTM = 20, .pegTTM = 20 };
	Stock stock17{ .symbol = "VC", .peTTM = 30, .pegTTM = 30 };
	Stock stock18{ .symbol = "VD", .peTTM = 10, .pegTTM = 30 };
	Stock stock19{ .symbol = "VE", .peTTM = 30, .pegTTM = 10 };
	Stock stock20{ .symbol = "VF", .peTTM = 30 };
	std::vector<Stock> valuationStocks{ stock15, stock16, stock17 };
	std::vector<Stock> asymmetricStocksVAL{ stock18, stock19 };
	std::vector<Stock> valuationStocksWithNAN{ stock15, stock16, stock20 };

	testFunction("valuation", 200.0 / 2.0, stock15, valuationStocks, &scoring::valuationScore);
	testFunction("valuation", 100.0 / 2.0, stock16, valuationStocks, &scoring::valuationScore);
	testFunction("valuation", 0, stock17, valuationStocks, &scoring::valuationScore);
	testFunction("valuation asymmetric", 50, stock18, asymmetricStocksVAL, &scoring::valuationScore);
	testFunction("valuation asymmetric", 50, stock19, asymmetricStocksVAL, &scoring::valuationScore);
	isNan("valuation missing 1 metric", stock20, valuationStocksWithNAN, &scoring::valuationScore);


	return 0;
}