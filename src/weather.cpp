#include "weather.hpp"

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