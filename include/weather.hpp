#pragma once

#include <fmt/color.h>
#include <string>

struct WeatherInfo {
    fmt::color color;
    std::string desc;
};

struct DailyForecast {
    std::string date;
    double tmax;
    double tmin;
    double precip;
    WeatherInfo info;
};

WeatherInfo weatherFromCode(int code);