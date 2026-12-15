#include "client.hpp"
#include <chrono>

using namespace tiddl;

TidalClient::TidalClient(const std::string &token, const std::string &cacheName, bool omitCache, std::string debugPath, std::function<std::string()> &onTokenExpiry):
	onTokenExpiry(onTokenExpiry), debugPath(debugPath), token(token), cli("https://api.tidal.com/v1") {
		cli.set_bearer_auth(token);
		cli.set_default_headers({
			{ "Accept", "application/json" }
        });
	}

std::string TidalClient::getToken() {
	return token;
}
void TidalClient::setToken(const std::string &token) {
	token = token;
	cli.set_bearer_auth(token);
}
nlohmann::json TidalClient::fetch(const nlohmann::json_validator &model, const std::string &endpoint, httplib::Params params, int attempt) {
    auto res = cli.Get(endpoint, params);
	if (!res || (res->status != httplib::StatusCode::OK_200 && res->status != httplib::StatusCode::Unauthorized_401)) {
		auto err = res.error();
		// TODO: handle err
		throw err;
	}
	if (res->status == httplib::StatusCode::Unauthorized_401) {
		std::string tok = onTokenExpiry();
		if (!tok.empty()) token = tok;
		return fetch(model, endpoint, params, MAX_RETRIES - 1);
	}
	/*log.debug(
		f"{endpoint} {params} '{'HIT' if res.from_cache else 'MISS'}' [{res.status_code}]",
	)*/
	nlohmann::json data;
	try {
		data = nlohmann::json::parse(res->body);
	} catch (const nlohmann::parse_error &err) {
		if (attempt >= MAX_RETRIES)
			errq->error("json decode failed after " + attempt + "attempts: " + err.what());
			return nlohmann::json::parse("{}");
		}

		// TODO: warnings
		//log.warning(f"JSON decode error, retrying {_attempt}/{MAX_RETRIES}")
		// TODO: threading/safety
		std::this_thread::sleep(std::chrono::seconds(RETRY_DELAY));

		return fetch(model, endpoint, params, ++attempt);
	}
	/*if self.debug_path:
		file = self.debug_path / f"{endpoint}.json"
		file.parent.mkdir(parents=True, exist_ok=True)

		file.write_text(
			json.dumps(
				{
					"status_code": res.status_code,
					"endpoint": endpoint,
					"params": params,
					"data": data,
				},
				indent=2,
			)
		)*/
	model.validate(data);
	return data;
}
