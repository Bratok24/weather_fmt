#include "console_view.hpp"

#include <fmt/color.h>
#include <fmt/format.h>

void printForecastTable(const std::vector<DailyForecast>& forecast) {
    fmt::print("\n{:^12} | {:^10} | {:^10} | {:^14} | {:^22}\n",
               "Дата", "Макс. °C", "Мин. °C", "Осадки, мм", "Погода");
    fmt::print("{:-^12}-+-{:-^10}-+-{:-^10}-+-{:-^14}-+-{:-^22}\n",
               "", "", "", "", "");

    for (const auto& day : forecast) {
        fmt::print(fg(day.info.color),
                   "{:^12} | {:^10.1f} | {:^10.1f} | {:^14.1f} | {:^22}\n",
                   day.date, day.tmax, day.tmin, day.precip, day.info.desc);
    }
}

void printFmtDemo() {
    fmt::print("\n=== Демонстрация форматирования fmt ===\n");

    const int n = 255;
    const double pi = 3.141592653589793;

    fmt::print("dec: {}, hex: {:#x}, oct: {:#o}, bin: {:#b}\n", n, n, n, n);
    fmt::print("pi .2f: {:.2f}\n", pi);
    fmt::print("pi .5f: {:.5f}\n", pi);
    fmt::print("pi scientific: {:.3e}\n", pi);
    fmt::print("выравнивание: |{:>10.2f}|{:<10.2f}|{:^10.2f}|\n", pi, pi, pi);
}