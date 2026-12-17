from logging import getLogger
from pathlib import Path

from tiddl.core.api.models import Track
#include <vector>
#include <utility>
#include <filesystem>
#include <nlohmann/json.hpp>

namespace tiddl {
namespace utils {

void saveTracks2m3u(std::vector<std::pair<std::string, nlohmann::json>> tracks, std::filesystem::path path);

}};
