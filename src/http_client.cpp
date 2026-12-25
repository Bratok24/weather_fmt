#include "http_client.hpp"

#include <curl/curl.h>
#include <fmt/format.h>
#include <stdexcept>

namespace {

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* out) {
    const size_t total = size * nmemb;
    out->append(static_cast<char*>(contents), total);
    return total;
}

} // namespace

std::string httpGet(const std::string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("Не удалось инициализировать libcurl");
    }

    std::string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        throw std::runtime_error(fmt::format("Ошибка curl: {}", curl_easy_strerror(res)));
    }
    return response;
}