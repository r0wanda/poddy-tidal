#include "download.hpp"
#include <httplib.h>

//from tiddl.core.api.models import TrackStream, VideoStream
//from .parse import parse_track_stream, parse_video_stream

using namespace tiddl::utils;

unsigned char *download(std::string base, std::vector<std::string> urls) {
    httplib::Client cli(base);

	static constexpr int BLOCK_SZ = 1024;

	size_t sz = BLOCK_SZ * urls.size();
	size_t i = 0;
	unsigned char *data = static_cast<unsigned char*>(malloc(sz));

	for (const std::string &url : urls) {
        cli.get(url, httplib::Headers(), [](const httplib::Response &res) -> bool {
			return res.status == httplib::StatusCode::OK_200;
		}, [&data](const unsigned char *res, size_t len) -> bool {
			if (i + len >= sz) {
				sz += BLOCK_SZ;
				data = static_cast<unsigned char*>(realloc(data, sz));
				if (!data) return false;
			}
			memcpy(data + i, res, len);
			i += len;
		});

    return data;
}


def get_track_stream_data(track_stream: TrackStream) -> tuple[bytes, str]:
    """Download data from track stream and return it with file extension."""

    urls, file_extension = parse_track_stream(track_stream)

    stream_data = download(urls)

    return stream_data, file_extension


def get_video_stream_data(video_stream: VideoStream) -> bytes:
    """Download data from video stream"""

    # there can be issue with memory.
    # currently we are loading data into ram
    # instead of writing it to file right away.

    urls = parse_video_stream(video_stream)

    stream_data = download(urls)

    return stream_data
