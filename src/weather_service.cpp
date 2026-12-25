#include "weather_service.hpp"
#include "http_client.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

std::vector<DailyForecast> parseForecastJson(const std::string& raw) {
    if (raw.empty()) {
        throw std::runtime_error("Пустой ответ от сервера");
    }

    json data = json::parse(raw);
    if (!data.contains("daily")) {
        throw std::runtime_error("В ответе API отсутствует поле daily");
    }

    const auto& daily = data["daily"];
    std::vector<DailyForecast> result;
    result.reserve(daily["time"].size());

    for (size_t i = 0; i < daily["time"].size(); ++i) {
        DailyForecast day;
        day.date   = daily["time"][i].get<std::string>();
        day.tmax   = daily["temperature_2m_max"][i].get<double>();
        day.tmin   = daily["temperature_2m_min"][i].get<double>();
        day.precip = daily["precipitation_sum"][i].get<double>();
        day.info   = weatherFromCode(daily["weather_code"][i].get<int>());
        result.push_back(day);
    }

    return result;
}

std::vector<DailyForecast> fetchTomskForecast() {
    const std::string url =
        "https://api.open-meteo.com/v1/forecast"
        "?latitude=56.48&longitude=84.98"
        "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_sum"
        "&forecast_days=5&timezone=auto";

    const std::string raw = httpGet(url);
    return parseForecastJson(raw);
}