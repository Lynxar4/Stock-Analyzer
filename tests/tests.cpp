#include "scoring.h"
#include "portfolio.h"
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
	Stock G1{ .symbol = "G1", .revenueGrowth3Y = 10, .epsGrowth3Y = 10};
	Stock G2{ .symbol = "G2", .revenueGrowth3Y = 20, .epsGrowth3Y = 20};
	Stock G3{ .symbol = "G3", .revenueGrowth3Y = 30, .epsGrowth3Y = 30};
	Stock G4{ .symbol = "G4", .revenueGrowth3Y = 30, .epsGrowth3Y = 30 };
	Stock G5{ .symbol = "G5", .revenueGrowth3Y = 50 };
	Stock G6{ .symbol = "G6" }; // nan stock
	std::vector<Stock> growthStocks{ G1, G2, G3, G4};
	std::vector<Stock> growthStocksWithNAN{ G1, G2, G3, G4, G5, G6};

	testFunction("growth", 0, G1, growthStocks, &scoring::growthScore);
	testFunction("growth", 100.0 / 3.0, G2, growthStocks, &scoring::growthScore);
	testFunction("growth (tie)", 200.0 / 3.0, G3, growthStocks, &scoring::growthScore);
	testFunction("growth (tie)", 200.0 / 3.0, G4, growthStocks, &scoring::growthScore);

	testFunction("growth with nan stock", 0, G1, growthStocksWithNAN, &scoring::growthScore);
	testFunction("growth with nan stock", (100.0 / 4.0 + 100.0 / 3.0) / 2, G2, growthStocksWithNAN, &scoring::growthScore);
	testFunction("growth with nan stock", (200.0 / 4.0 + 200.0 / 3.0) / 2, G3, growthStocksWithNAN, &scoring::growthScore);
	testFunction("growth missing 1 metric", 100.0, G5, growthStocksWithNAN, &scoring::growthScore);
	isNan("nan stock", G6, growthStocksWithNAN, &scoring::growthScore);

	std::cout << '\n';

	Stock P1{ .symbol = "P1", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 10 };
	Stock P2{ .symbol = "P2", .grossMarginTTM = 20, .operatingMarginTTM = 20, .roeTTM = 20, .roicTTM = 20 };
	Stock P3{ .symbol = "P3", .grossMarginTTM = 30, .operatingMarginTTM = 30, .roeTTM = 30, .roicTTM = 30 };
	Stock P4{ .symbol = "P4", .grossMarginTTM = 40, .operatingMarginTTM = 40, .roeTTM = 40};
	Stock P5{ .symbol = "P5", .grossMarginTTM = 50, .operatingMarginTTM = 50}; // nan stock
	std::vector<Stock> profitabilityStocks{ P1, P2, P3 };
	std::vector<Stock> profitabilityStocksWithNAN{ P1, P2, P3, P4, P5 };

	testFunction("profitability", 0, P1, profitabilityStocks, &scoring::profitabilityScore);
	testFunction("profitability", 100.0 / 2.0, P2, profitabilityStocks, &scoring::profitabilityScore);
	testFunction("profitability", 200.0 / 2.0, P3, profitabilityStocks, &scoring::profitabilityScore);

	testFunction("profitability with nan stock", (100.0 / 4.0 + 100.0 / 4.0 + 100.0 / 3.0 + 100.0 / 2.0) / 4, P2, profitabilityStocksWithNAN, &scoring::profitabilityScore);
	testFunction("profitability with nan stock", (200.0 / 4.0 + 200.0 / 4.0 + 200 / 3.0 + 200 / 2.0) / 4, P3, profitabilityStocksWithNAN, &scoring::profitabilityScore);
	testFunction("profitability missing 1 metric", (300.0 / 4.0 + 300.0 / 4.0 + 300.0 / 3.0) / 3, P4, profitabilityStocksWithNAN, &scoring::profitabilityScore);
	isNan("nan stock", P5, profitabilityStocksWithNAN, &scoring::profitabilityScore);

	Stock P6{ .symbol = "P6", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 20 };
	Stock P7{ .symbol = "P7", .grossMarginTTM = 10, .operatingMarginTTM = 10, .roeTTM = 20, .roicTTM = 10 };
	Stock P8{ .symbol = "P8", .grossMarginTTM = 10, .operatingMarginTTM = 20, .roeTTM = 10, .roicTTM = 10 };
	Stock P9{ .symbol = "P9", .grossMarginTTM = 20, .operatingMarginTTM = 10, .roeTTM = 10, .roicTTM = 10 };
	std::vector<Stock> asymmetricStocks{ P6, P7, P8, P9 };

	// I got 100.0 / 4.0 by doing (300 / 3.0 + 0 + 0 + 0) / 4 
	testFunction("profitability asymmetric", 100.0 / 4.0, P6, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, P7, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, P8, asymmetricStocks, &scoring::profitabilityScore);
	testFunction("profitability asymmetric", 100.0 / 4.0, P9, asymmetricStocks, &scoring::profitabilityScore);

	std::cout << '\n'; // For valuation a lower metric is better
	
	Stock V1{ .symbol = "V1", .peTTM = 10, .pegTTM = 10 };
	Stock V2{ .symbol = "V2", .peTTM = 20, .pegTTM = 20 };
	Stock V3{ .symbol = "V3", .peTTM = 30, .pegTTM = 30 };
	Stock V4{ .symbol = "V4", .peTTM = 10, .pegTTM = 30 };
	Stock V5{ .symbol = "V5", .peTTM = 30, .pegTTM = 10 };
	Stock V6{ .symbol = "V6", .peTTM = 30 };
	Stock V7{ .symbol = "V7" }; // nan stock
	std::vector<Stock> valuationStocks{ V1, V2, V3 };
	std::vector<Stock> asymmetricStocksVAL{ V4, V5 };
	std::vector<Stock> valuationStocksWithNAN{V1, V2, V3, V4, V5, V6, V7};

	testFunction("valuation", 200.0 / 2.0, V1, valuationStocks, &scoring::valuationScore);
	testFunction("valuation", 100.0 / 2.0, V2, valuationStocks, &scoring::valuationScore);
	testFunction("valuation", 0, V3, valuationStocks, &scoring::valuationScore);

	testFunction("valuation asymmetric", 50, V4, asymmetricStocksVAL, &scoring::valuationScore);
	testFunction("valuation asymmetric", 50, V5, asymmetricStocksVAL, &scoring::valuationScore);

	testFunction("valuation with nan stock", 400.0 / 10, V4, valuationStocksWithNAN, &scoring::valuationScore);
	testFunction("valuation missing 1 metric", 0, V6, valuationStocksWithNAN, &scoring::valuationScore);
	isNan("nan stock", V7, valuationStocksWithNAN, &scoring::valuationScore);

	return 0;
}