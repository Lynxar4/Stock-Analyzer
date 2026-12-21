#include "price.h"
#include "fstream"
#include <iostream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <optional>
#include <vector>
#include <string>
#include <filesystem>

namespace price
{
	std::optional<std::vector<Price>> loadPrices(const std::string& fileName)
	{
		std::ifstream file(fileName);
		if (!file)
		{
			std::cerr << "The file " << fileName << " could not be read.\n";
			std::cerr << "Full path: " << std::filesystem::absolute(fileName).string() << '\n';
			return std::nullopt;
		}

		// skip the first line
		file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		std::string line{};
		std::vector<Price> prices{};

		while (std::getline(file, line))
		{
			if (line.empty())
			{
				continue;
			}
			Price price{};
			std::string field;
			std::istringstream iss(line);

			std::getline(iss, field, ','); // updates comma separated data into field
			price.date = field;

			std::getline(iss, field, ',');
			if (field.empty())
			{
				std::cerr << "line " << line << " was empty.\n";
				continue;
			}
			if (field.front() == '$')
			{
				field.erase(0, 1);
				price.closingPrice = std::stod(field);
			}

			prices.push_back(price);
		}

		std::reverse(prices.begin(), prices.end());
		return prices;
	}
}
