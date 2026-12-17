#include "m3u.hpp"
#include <fstream>

void tiddl::utils::saveTracks2m3u(std::vector<std::pair<std::string, nlohmann::json>> tracks, std::filesystem::path path) {
    /*"""
    tracks_with_path: [track_path, Track]
    path: m3u file location
    filename: name of the m3u file
    """*/

    path.replace_extension(".m3u")

    //log.debug(f"{path=}, {file=}")

    if (tracks.empty()) {
        log.warning(f"can't save '{file}', no tracks")
        return;
	}

    try {
        std::filesystem::create_directories(file.parent_path());

        std::ofstream f(file);
        f << "#EXTM3U\n";
        for (const auto &tr : tracks) {
            try {
				f << "#EXTINF:" << tr.at("duration") << ",";
				if (tr.contains("artist")) {
					f << tr.at("artist").at("name");
				}
				f << " - " << tr.at("title") << "\n" << tr.at("track_path") << "\n";
        		
			} catch (const std::exception &err) {
				// TODO: error handling
				continue;
			}
		//log.debug(f"saved m3u file as '{file}' with {len(tracks_with_path)} tracks")
	} catch (const std::exception &err) {
        // TODO: log.error(f"can't save m3u file: {e}")
	}
}
