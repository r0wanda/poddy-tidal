#pragma once
#include <string>
#include <functional>
#include <nlohmann/json.hpp>
#include <nlohmann/json-schema.hpp>
#include <httplib.h>

#ifndef MAX_RETRIES
#define MAX_RETRIES 5
#endif

#ifndef RETRY_DELAY
#define RETRY_DELAY 2
#endif

namespace tiddl {
class TidalClient {
public:
	TidalClient(const std::string &token, const std::string &cacheName, bool omitCache, std::string debugPath, std::function<std::string()> &onTokenExpiry);

    std::string getToken();

    void setToken(const std::string &token);

    nlohmann::json fetch(const nlohmann::json_validator &model, const std::string &endpoint, httplib::Params params, int expireAfter = -1, int attempt = 1);
private:
	httplib::Client cli;
	std::string token;
    std::string debugPath;
    std::function<std::string()> &onTokenExpiry;
};

}; // namespace tiddl
