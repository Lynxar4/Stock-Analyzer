#define CPPHTTPLIB_OPENSSL_SUPPORT

#include "finnhub.h"
#include "config.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include "httplib.h"

using json = nlohmann::json;

namespace
{
	double getMetric(const json& metric, const std::string& key)
	{
		auto it{ metric.find(key) };
		if (it == metric.end() || !it->is_number())
		{
			return config::kMissing;
		}
		return it->get<double>();
	}

	std::string createURL(const std::string& symbol, const std::string& apiKey, std::string_view function)
	{
		if (function == "quote")
		{
			return "https://finnhub.io/api/v1/quote?symbol=" + symbol + "&token=" + apiKey;
		}
		else if (function == "metric")
		{
			return "https://finnhub.io/api/v1/stock/metric?symbol=" + symbol + "&metric=all&token=" + apiKey;
		}
		else
		{
			throw std::runtime_error("Function was not valid");
		}
	}

	std::optional<json> getData(const std::string& symbol, const std::string& apiKey, std::string_view function)
	{
		httplib::Client cli("https://finnhub.io");
		std::string URL{ createURL(symbol, apiKey, function) };
		auto res = cli.Get(URL);
		if (res && res->status == 200)
		{
			json data = json::parse(res->body, nullptr, false);
			if (data.is_discarded())
			{
				std::cerr << "Json parse error for " << symbol << " Status: " << res->status << '\n';
				return std::nullopt;
			}
			if (function == "quote")
			{
				if (data["c"] == 0)
				{
					std::cout << "Invalid symbol: " << symbol << '\n';
					return std::nullopt;
				}
			}
			else if (function == "metric")
			{
				if (data["metric"].empty())
				{
					std::cout << "Invalid symbol: " << symbol << '\n';
					return std::nullopt;
				}
			}
			return data;
		}
		else if (res && res->status == 429)
		{
			std::cout << "You reached your rate limit.\n";
			return std::nullopt;
		}
		else
		{
			std::cout << "Request failed.\n";
			return std::nullopt;
		}
	}

	double getLatestQuarterly(const json& data, const std::string& key)
	{
		try
		{
			const json& list{ data.at("series").at("quarterly").at(key) }; // JSON array of {period, v} entries for this metric
			return list.at(0).at("v").get<double>() * 100.0;
		}
		catch (const json::exception&)
		{
			return config::kMissing;
		}
	}

	double checkPE(double ratio)
	{
		if (ratio <= 0)
		{
			return config::kMissing;
		}
		return ratio;
	}
}

std::optional<Stock> getStock(const std::string& symbol, const std::string& apiKey)
{
	std::optional<json> quoteData{ getData(symbol, apiKey, "quote") }; // Get price data
	if (!quoteData)
	{
		return std::nullopt;
	}

	std::optional<json> metricData{ getData(symbol, apiKey, "metric") };
	if (!metricData)
	{
		return std::nullopt;
	}

	try
	{
		const json& metric{ (*metricData).at("metric") };
		Stock stock{};
		stock.symbol = symbol;
		stock.price = (*quoteData)["c"].get<double>();
		stock.revenueGrowth3Y = getMetric(metric, "revenueGrowth3Y");
		stock.epsGrowth3Y = getMetric(metric, "epsGrowth3Y");
		stock.grossMarginTTM = getMetric(metric, "grossMarginTTM");
		stock.operatingMarginTTM = getMetric(metric, "operatingMarginTTM");
		stock.roeTTM = getMetric(metric, "roeTTM");
		stock.roicTTM = getLatestQuarterly(*metricData, "roicTTM");
		stock.peTTM = checkPE(getMetric(metric, "peTTM"));
		stock.pegTTM = checkPE(getMetric(metric, "pegTTM"));

		return stock;
	}
	catch (const json::exception&)
	{
		std::cout << "Missing or invalid data for this stock.\n";
		return std::nullopt;
	}
}