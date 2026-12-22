#include "core/path_encoding.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace rasync {

#ifdef _WIN32
namespace {

std::string recode(const std::string& s, UINT from, UINT to) {
    if (s.empty() || from == to) return s;
    const int in  = static_cast<int>(s.size());
    const int mid = ::MultiByteToWideChar(from, 0, s.data(), in, nullptr, 0);
    if (mid <= 0) return s;
    std::wstring wide(static_cast<size_t>(mid), L'\0');
    ::MultiByteToWideChar(from, 0, s.data(), in, wide.data(), mid);

    const int n = ::WideCharToMultiByte(to, 0, wide.data(), mid, nullptr, 0, nullptr, nullptr);
    if (n <= 0) return s;
    std::string out(static_cast<size_t>(n), '\0');
    ::WideCharToMultiByte(to, 0, wide.data(), mid, out.data(), n, nullptr, nullptr);
    return out;
}

} // namespace

// GetACP rather than CP_ACP, so a process whose code page already is UTF-8 is
// recognised and nothing is converted.
std::string to_utf8_path(const std::string& path)   { return recode(path, ::GetACP(), CP_UTF8); }
std::string from_utf8_path(const std::string& utf8) { return recode(utf8, CP_UTF8, ::GetACP()); }

#else

std::string to_utf8_path(const std::string& path)   { return path; }
std::string from_utf8_path(const std::string& utf8) { return utf8; }

#endif

} // namespace rasync
