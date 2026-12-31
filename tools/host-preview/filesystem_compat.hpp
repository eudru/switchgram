#pragma once

#include <string>

namespace sporegram::host_preview {

inline std::string resolve_path(const std::string& path) {
#if defined(_WIN32)
    if (path.rfind("romfs:/", 0) == 0) return "romfs/" + path.substr(7);
    if (path.rfind("sdmc:/", 0) == 0) return "sdmc/" + path.substr(6);
#endif
    return path;
}

}  // namespace sporegram::host_preview
