#pragma once
#include <string_view>
#include <limits>

namespace config
{
	constexpr std::string_view backtestFolder{ "backtest/" };
	constexpr bool debug{ false };
	constexpr double kMissing{ std::numeric_limits<double>::quiet_NaN() };
	constexpr int trainingPercent{ 80 };
}