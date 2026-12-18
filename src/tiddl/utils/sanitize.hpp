#pragma once
#include <regex>
#include <string>

namespace tiddl {
namespace utils {
const std::regex SANITIZE_REGEX{"[\\/:\"*?<>|]+"};
/**
 * Function used to sanitize file paths.
   Sometimes resources from Tidal contain
   forbidden characters that we need to remove.
 */
inline std::string sanitizeString(const std::string &str) {
    return std::regex_replace(str.cbegin(), str.cend(), SANITIZE_REGEX, "");
}

}} // namespace 
