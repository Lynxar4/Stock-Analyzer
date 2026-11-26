#pragma once
#include "stock.h"
#include <optional>
#include <string>

std::optional<Stock> getStock(const std::string& symbol, const std::string& apiKey);
