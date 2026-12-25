#pragma once

#include "weather.hpp"
#include <string>
#include <vector>

std::vector<DailyForecast> parseForecastJson(const std::string& raw);
std::vector<DailyForecast> fetchTomskForecast();