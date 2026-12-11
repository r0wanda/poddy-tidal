#pragma once
#include <string>
#include <functional>
#include <nlohmann/json.hpp>
#include <nlohmann/json-schema.hpp>
#include <httplib.h>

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
    CachedSession session;
    std::function<std::string()> &on_token_expiry;
};

}; // namespace tiddl
