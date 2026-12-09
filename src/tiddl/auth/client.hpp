#include <string>
#include <utility>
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
}

}; // namespace tiddl
