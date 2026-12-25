cmake_minimum_required(VERSION 3.20)
project(weather_fmt CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(fmt CONFIG REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Catch2 3 REQUIRED)

add_library(weather_core STATIC
    src/weather.cpp
    src/http_client.cpp
    src/weather_service.cpp
    src/console_view.cpp
)
target_include_directories(weather_core PUBLIC include)
target_link_libraries(weather_core PUBLIC
    fmt::fmt
    CURL::libcurl
    nlohmann_json::nlohmann_json
)

add_executable(weather_fmt main.cpp)
target_link_libraries(weather_fmt PRIVATE weather_core)

add_executable(weather_tests tests/test_weather.cpp)
target_link_libraries(weather_tests PRIVATE weather_core Catch2::Catch2WithMain)