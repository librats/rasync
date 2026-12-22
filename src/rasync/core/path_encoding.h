#pragma once

/**
 * @file path_encoding.h
 * @brief The seam between rasync's narrow paths and libraries that want UTF-8.
 *
 * Every path in rasync is a `std::string` in the encoding the platform's narrow
 * APIs take: plain bytes on POSIX, the process code page on Windows, because that
 * is what `argv`, `std::filesystem::path::string()` and the `...A` calls in
 * file_stat.cpp all speak. librats and the libdegitx helpers under it take UTF-8
 * on every system. On POSIX those are the same bytes; on Windows handing one to
 * the other unconverted fails for exactly the non-ASCII names — a profile
 * directory under a Cyrillic user name is enough — so a path is converted
 * where it crosses, here, and nowhere else.
 */

#include <string>

namespace rasync {

/// A rasync path as librats and degitx take it. The identity on POSIX.
std::string to_utf8_path(const std::string& path);

/// The way back, for names a directory listing returned. The identity on POSIX.
/// On Windows a name the code page cannot express comes back with replacement
/// characters, so it names nothing and the caller's next lookup skips it.
std::string from_utf8_path(const std::string& utf8);

} // namespace rasync
