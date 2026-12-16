#pragma once
#include <string>
#include <vector>

//from tiddl.core.api.models import TrackStream, VideoStream
//from .parse import parse_track_stream, parse_video_stream

namespace tiddl {
namespace utils {

unsigned char *download(std::string base, std::vector<std::string> urls);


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
