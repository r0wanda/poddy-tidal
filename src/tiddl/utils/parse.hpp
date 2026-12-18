#pragma once
//from m3u8 import M3U8

#include <array>
#include <string>
#include <vector>
#include <base64.hpp>
#include <tinyxml2.h>
//from xml.etree.ElementTree import fromstring

//from tiddl.core.api.models import TrackStream, VideoStream

namespace tiddl {
namespace utils {

static const std::array<std::string, 2> DOLBY_CODECS{"eac3", "ac4"};


std::pair<std::vector<std::string>, std::string> parseManifestXML(const std::string &xmlContent) {
    /*
    Parses XML manifest file of the track.
    */

    static const std::string NS = "{urn:mpeg:dash:schema:mpd:2011}";

	XMLDocument tree;
	tree.Parse(xmlContent.c_str(), xmlContent.size());

    representationElement = tree.find(
        f"{NS}Period/{NS}AdaptationSet/{NS}Representation"
    )
    if representationElement is None:
        raise ValueError("Representation element not found")

    codecs = representationElement.get("codecs", "")

    segmentElement = representationElement.find(f"{NS}SegmentTemplate")
    if segmentElement is None:
        raise ValueError("SegmentTemplate element not found")

    url_template = segmentElement.get("media")
    if url_template is None:
        raise ValueError("No `media` attribute in SegmentTemplate")

    timelineElements = segmentElement.findall(f"{NS}SegmentTimeline/{NS}S")
    if not timelineElements:
        raise ValueError("SegmentTimeline elements not found")

    int total = 0;
    for element in timelineElements:
        total++;
        count = element.get("r")
        if count is not None:
            total += int(count)

    std::vector<std::string> urls{};
	for (int i = 0; i <= total + 1; i++) {
		[url_template.replace("$Number$", str(i)) for i in range(0, total + 1)]
	}

    return { urls, codecs };
}

struct TrackManifest {
    std::string mimeType;
    std::string codecs;
    std::string encryptionType;
    std::vector<std::string> urls;
};
std::pair<std::vector<std::string>, std::string> parseTrackStream(TrackStream &track) {
    /*
    Parse URLs and file extension from `track_stream`

    | Quality Level   | Codec Type | Manifest MIME Type        | MIME Type  |
    | --------------- | ---------- | ------------------------- | ---------- |
    | LOW             | m4a        | application/vnd.tidal.bts | audio/mp4  |
    | HIGH            | m4a        | application/vnd.tidal.bts | audio/mp4  |
    | LOSSLESS        | flac       | application/vnd.tidal.bts | audio/flac |
    | HI_RES_LOSSLESS | m4a        | application/dash+xml      | audio/mp4  |
    */
    decoded_manifest = b64decode(track_stream.manifest).decode()

    match track_stream.manifestMimeType:
        case "application/vnd.tidal.bts":
            track_manifest = TrackManifest.model_validate_json(decoded_manifest)
            urls, codecs = track_manifest.urls, track_manifest.codecs

        case "application/dash+xml":
            urls, codecs = parse_manifest_XML(decoded_manifest)

	std::string ext;
    if (codecs == "flac") {
        ext = ".flac";
        if track_stream.audioQuality == "HI_RES_LOSSLESS":
            file_extension = ".m4a"
	} else if (codecs.startswith("mp4") or codecs in DOLBY_CODECS)
    	ext = ".m4a";
	} else {
        raise ValueError(f"Unknown codecs `{codecs}` (trackId {track_stream.trackId}")
	}
    return urls, file_extension
}

class VideoManifest {
    std::string mimeType;
    std::vector<std::string> urls;
};
def parse_video_stream(video_stream: VideoStream) -> list[str]:
    """Parse `video_stream` manifest and return video urls"""

    decoded_manifest = b64decode(video_stream.manifest).decode()
    manifest = VideoManifest.model_validate_json(decoded_manifest)

    with Session() as s:
        # get all qualities
        req = s.get(manifest.urls[0])
        m3u8 = M3U8(req.text)

        # get highest quality
        uri = m3u8.playlists[-1].uri

        if not uri:
            raise ValueError("M3U8 Playlist does not have `uri`.")

        req = s.get(uri)
        video = M3U8(req.text)

    if not video.files:
        raise ValueError("M3U8 Playlist is empty.")

    urls = [url for url in video.files if url]

    return urls
