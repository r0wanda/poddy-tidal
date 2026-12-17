#pragma once
#include <string>
#include <algorithm>

namespace tiddl {

class Cover {
public:
    Cover(const std::string &uid, size_t size = 1280): uid(uid), data(nullptr) {
        if (size > 1280) {
            // TODO: log.warning(f"can not set cover size higher than 1280 (user set: {size})")
            size = 1280;
		}

        std::string formatted(uid);
		std::replace(formatted.begin(), formatted.end(), '-', '/');
		std::string sizeStr = std::to_string(size);

        url = "https://resources.tidal.com/images/" + formatted + "/" + sizeStr + "x" + sizeStr + ".jpg";
	}
    unsigned char *fetchData() {
        req = requests.get(self.url)

        if req.status_code != 200:
            log.error(f"could not download cover. ({req.status_code}) {self.url}")
            self.data = b""
            return b""

        log.debug(f"got cover data of {self.url}")

        self.data = req.content

        return req.content

    def save_to_directory(self, path: Path):
        file = path.with_suffix(".jpg")

        if file.exists():
            log.debug(f"cover exists ({file})")
            return

        if not self.data:
            self.data = self.fetch_data()

            if not self.data:
                log.debug(f"cover data is empty ({file})")
                return

        file.parent.mkdir(parents=True, exist_ok=True)

        try:
            file.write_bytes(self.data)
        except FileNotFoundError as e:
            log.error(f"could not save cover. {file} -> {e}")
private:
	unsigned char *data;
	std::string url;
	const std::string uid;
};

}; // namespace tiddl
