#include "console_view.hpp"
#include "weather_service.hpp"

#include <fmt/format.h>
#include <exception>

int main() {
    try {
        fmt::print("Запрос погоды для Томска...\n");
        const auto forecast = fetchTomskForecast();
        printForecastTable(forecast);
        printFmtDemo();
    } catch (const std::exception& e) {
        fmt::print(stderr, "Ошибка: {}\n", e.what());
        return 1;
    }
    return 0;
}