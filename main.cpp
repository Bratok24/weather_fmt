#include <curl/curl.h>
#include <fmt/color.h>
#include <fmt/format.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>

using json = nlohmann::json;

struct WeatherInfo {
    fmt::color color;
    std::string desc;
};

WeatherInfo weatherFromCode(int code) {
    using fmt::color;
    switch (code) {
        case 0:                    return {color::gold,            "Ясно ☀"};
        case 1:                    return {color::yellow,          "Преим. ясно"};
        case 2:                    return {color::light_gray,      "Переменная облачность"};
        case 3:                    return {color::gray,            "Пасмурно"};
        case 45: case 48:          return {color::light_slate_gray,"Туман"};
        case 51: case 53: case 55: return {color::light_sky_blue,  "Морось"};
        case 61: case 63: case 65: return {color::steel_blue,      "Дождь"};
        case 66: case 67:          return {color::steel_blue,      "Ледяной дождь"};
        case 71: case 73: case 75: return {color::light_cyan,      "Снег ❄"};
        case 77:                   return {color::light_cyan,      "Снежные зёрна"};
        case 80: case 81: case 82: return {color::dodger_blue,     "Ливень"};
        case 85: case 86:          return {color::light_cyan,      "Снегопад"};
        case 95:                   return {color::purple,          "Гроза ⛈"};
        case 96: case 99:          return {color::magenta,         "Гроза с градом"};
        default:                   return {color::white,           "Неизвестно"};
    }
}

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* out) {
    size_t total = size * nmemb;
    out->append(static_cast<char*>(contents), total);
    return total;
}

std::string httpGet(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string response;
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fmt::print(stderr, "Ошибка curl: {}\n", curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    return response;
}

int main() {
    // Прогноз для Томска (56.48, 84.98) на 5 дней
    std::string url =
        "https://api.open-meteo.com/v1/forecast"
        "?latitude=56.48&longitude=84.98"
        "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_sum"
        "&forecast_days=5&timezone=auto";

    fmt::print("Запрос погоды для Томска...\n");
    std::string raw = httpGet(url);

    if (raw.empty()) {
        fmt::print(stderr, "Пустой ответ от сервера.\n");
        return 1;
    }

    try {
        json data = json::parse(raw);

        if (!data.contains("daily")) {
            fmt::print(stderr, "Ошибка API: {}\n", raw);
            return 1;
        }

        auto& daily = data["daily"];

        fmt::print("\n{:^12} | {:^10} | {:^10} | {:^14} | {:^22}\n",
                   "Дата", "Макс. °C", "Мин. °C", "Осадки, мм", "Погода");
        fmt::print("{:-^12}-+-{:-^10}-+-{:-^10}-+-{:-^14}-+-{:-^22}\n",
                   "", "", "", "", "");

        for (size_t i = 0; i < daily["time"].size(); ++i) {
            int code = daily["weather_code"][i].get<int>();
            auto info = weatherFromCode(code);

            double tmax = daily["temperature_2m_max"][i].get<double>();
            double tmin = daily["temperature_2m_min"][i].get<double>();
            double prec = daily["precipitation_sum"][i].get<double>();

            fmt::print(fg(info.color),
                       "{:^12} | {:^10.1f} | {:^10.1f} | {:^14.1f} | {:^22}\n",
                       daily["time"][i].get<std::string>(),
                       tmax, tmin, prec, info.desc);
        }
    } catch (const std::exception& e) {
        fmt::print(stderr, "Ошибка разбора JSON: {}\n", e.what());
        fmt::print(stderr, "Сырой ответ: {}\n", raw);
        return 1;
    }

    fmt::print("\n=== Демонстрация форматирования fmt ===\n");
int n = 255;
double pi = 3.141592653589793;

fmt::print("dec: {}, hex: {:#x}, oct: {:#o}, bin: {:#b}\n", n, n, n, n);
fmt::print("pi .2f: {:.2f}\n", pi);
fmt::print("pi .5f: {:.5f}\n", pi);
fmt::print("pi scientific: {:.3e}\n", pi);
fmt::print("выравнивание: |{:>10.2f}|{:<10.2f}|{:^10.2f}|\n", pi, pi, pi);

    return 0;
}