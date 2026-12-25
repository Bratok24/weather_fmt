#include <catch2/catch_test_macros.hpp>

#include "weather.hpp"
#include "weather_service.hpp"

#include <string>

TEST_CASE("weatherFromCode: известные коды WMO", "[weather]") {
    auto clear = weatherFromCode(0);
    REQUIRE(clear.desc.find("Ясно") != std::string::npos);
    REQUIRE(clear.color == fmt::color::gold);

    auto snow = weatherFromCode(71);
    REQUIRE(snow.desc.find("Снег") != std::string::npos);
    REQUIRE(snow.color == fmt::color::light_cyan);

    auto storm = weatherFromCode(95);
    REQUIRE(storm.desc.find("Гроза") != std::string::npos);
    REQUIRE(storm.color == fmt::color::purple);
}

TEST_CASE("weatherFromCode: неизвестный код", "[weather]") {
    auto unknown = weatherFromCode(999);
    REQUIRE(unknown.desc == "Неизвестно");
    REQUIRE(unknown.color == fmt::color::white);
}

TEST_CASE("parseForecastJson: корректный JSON", "[service]") {
    const std::string sample = R"({
        "daily": {
            "time": ["2026-12-25", "2026-12-26"],
            "weather_code": [0, 71],
            "temperature_2m_max": [-5.5, -10.2],
            "temperature_2m_min": [-12.0, -18.5],
            "precipitation_sum": [0.0, 2.5]
        }
    })";

    auto res = parseForecastJson(sample);
    REQUIRE(res.size() == 2);

    REQUIRE(res[0].date == "2026-12-25");
    REQUIRE(res[0].tmax == -5.5);
    REQUIRE(res[0].tmin == -12.0);
    REQUIRE(res[0].precip == 0.0);
    REQUIRE(res[0].info.desc.find("Ясно") != std::string::npos);

    REQUIRE(res[1].date == "2026-12-26");
    REQUIRE(res[1].tmax == -10.2);
    REQUIRE(res[1].precip == 2.5);
    REQUIRE(res[1].info.desc.find("Снег") != std::string::npos);
}

TEST_CASE("parseForecastJson: ошибки", "[service]") {
    REQUIRE_THROWS_AS(parseForecastJson(""), std::runtime_error);
    REQUIRE_THROWS_AS(parseForecastJson("{}"), std::runtime_error);
    REQUIRE_THROWS(parseForecastJson("не json"));
}