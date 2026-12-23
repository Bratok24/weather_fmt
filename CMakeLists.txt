cmake_minimum_required(VERSION 3.20)
project(weather_fmt CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(fmt CONFIG REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(weather_fmt main.cpp)
target_link_libraries(weather_fmt PRIVATE
    fmt::fmt
    CURL::libcurl
    nlohmann_json::nlohmann_json
)