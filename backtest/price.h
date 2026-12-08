#pragma once
#include <optional>
#include <string>
#include <vector>

struct Price
{
	std::string date{};
	double closingPrice{};
};

namespace price
{
	std::optional<std::vector<Price>> loadPrices(const std::string& fileName);
}
