#pragma once
#include <string>
#include <utility>
#include <httplib.h>
#include <nlohmann/json.hpp>

namespace tiddl {

class AuthClient {
public:
	AuthClient();

    nlohmann::json getDeviceAuth();
    nlohamnn::json getAuth(const std::string &deviceCode);
    nlohmann::json refreshToken(const std::string &refreshToken);
    void logoutToken(const std::string &accessToken);
	
	static std::pair<std::string, std::string> getAuthCredentials();
private:
	httplib::Client cli;
	httplib::Client logoutCli;
	std::string clientId;
	std::string clientSecret;
}

}; // namespace tiddl
