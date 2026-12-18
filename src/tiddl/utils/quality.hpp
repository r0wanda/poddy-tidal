#pragma once
#include <string>
#include <unordered_map>

//from tiddl.core.api.models import StreamVideoQuality, TrackQuality

namespace tiddl {
namespace utils {

enum class TRACK_QUALITY {
	LOW,
	NORMAL,
	HIGH,
	MAX
};
enum class VIDEO_QUALITY {
	SD,
	HD,
	FHD
};

const std::unordered_map<TRACK_QUALITY, std::string> TRACK_QUALITIES{
    { TRACK_QUALITY::LOW, "LOW" },
    { TRACK_QUALITY::NORMAL, "HIGH" },
    { TRACK_QUALITY::HIGH, "LOSSLESS" },
    { TRACK_QUALITY::MAX, "HI_RES_LOSSLESS" }
};

const std::unordered_map<VIDEO_QUALITY, std::string> VIDEO_QUALITIES{
    { VIDEO_QUALITY::SD, "LOW" },
    { VIDEO_QUALITY::HD, "MEDIUM" },
    { VIDEO_QUALITY::FHD, "HIGH" }
};

}}; // namespace tiddl
