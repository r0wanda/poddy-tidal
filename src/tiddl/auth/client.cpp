/*import base64
import logging
from os import environ
from requests import request
from typing import Any, TypeAlias

from tiddl.core.auth.exceptions import AuthClientError

log = logging.getLogger("tiddl")*/
#include <cstdlib>
#include <algorithm>
#include <base64.hpp>
#include "client.hpp"

namespace tiddl {

std::pair<std::string, std::string> AuthClient::getAuthCredentials() {
    static constexpr char ENVKEY[] = "TIDDL_AUTH";
	static constexpr std::string b64Data = "NE4zbjZRMXg5NUxMNUs3cDtvS09YZkpXMzcxY1g2eGFaMFB5aGdHTkJkTkxsQlpkNEFLS1lvdWdNamlrPQ==";
	static std::string decoded;

    std::string clientId, clientSecret;

    if (const char *envv = std::getenv(ENVKEY)) {
		decoded = envv;
	} else {
		Base64::Decode(b64Data, decoded);
	}

    //log.debug(f"{client_id=}, {bool(env_value)=}")
	auto it = std::find(decoded.begin(), decoded.end(), ';');
	if (it == decoded.end()) {
		// TODO:
	} else {
		clientId = std::string(decoded.begin(), it);
		clientSecret = std::string(++it, decoded.end());
	}

    return { clientId, clientSecret };
}

AuthClient::AuthClient(): cli("https://auth.tidal.com/v1/oauth2"), logoutCli("https://api.tidal.com/v1/logout") {
	auto creds = getAuthCredentials();
	clientId = creds.first;
	clientSecret = creds.second;
}
nlohmann::json AuthClient::getDeviceAuth() {
	std::string body =  "{\"client_id\": " + clientId + ", \"scope\": \"r_usr+w_usr+w_sub\"}";
    auto res = cli.Post("/device_authorization", body, "application/json");
	if (res && res->status == httplib::StatusCode::OK_200) {
		return nlohmann::json::parse(res->body);
	}
	auto err = res.error();
	// TODO: handle err
	return nlohmann::json::parse("{}");
}
nlohmann::json AuthClient::getAuth(std::string deviceCode) {
	nlohmann::json body = {
		{ "client_id", clientId },
		{ "device_code", deviceCode },
		{ "grant_type", "urn:ietf:params:oauth:grant-type:device_code" },
    	{ "scope", "r_usr+w_usr+w_sub" },
	};
	cli.set_basic_auth(clientId, clientSecret);
    auto res = cli.Post("/token", body.dump(), "application/json");

    if (res && res->status == httplib::StatusCode::OK_200) {
		return nlohmann::json::parse(res->body);
	}
    auto err = res.error();
	// TODO: handle err
	return nlohmann::json::parse("{}");
}

nlohmann::json AuthClient::refreshToken(std::string refreshToken) {
	nlohmann::json body = {
		{ "client_id", clientId },
		{ "refresh_token", refreshToken },
		{ "grant_type", "refresh_token" },
    	{ "scope", "r_usr+w_usr+w_sub" },
	};
	cli.set_basic_auth(clientId, clientSecret);
    auto res = cli.Post("/token", body.dump(), "application/json");

    if (res && res->status == httplib::StatusCode::OK_200) {
		return nlohmann::json::parse(res->body);
	}
    auto err = res.error();
	// TODO: handle err
	return nlohmann::json::parse("{}");
}

void AuthClient::logoutToken(std::string accessToken) {
	logoutCli.set_bearer_auth(accessToken);
	auto res = logoutCli.Post("/");
	if (res && res->status == httplib::StatusCode::OK_200) {
		return;
	}
    auto err = res.error();
	// TODO: handle err
}

}; // namespace tiddl
