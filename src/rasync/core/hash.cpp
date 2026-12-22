#include "core/hash.h"

#include "core/path_encoding.h"

#include <degitx/sys/file.hpp>

#include <bit>
#include <span>
#include <vector>

namespace rasync {

std::string to_hex(const Hash& h) {
    static const char* k = "0123456789abcdef";
    std::string out(h.size() * 2, '0');
    for (size_t i = 0; i < h.size(); ++i) {
        out[2 * i]     = k[h[i] >> 4];
        out[2 * i + 1] = k[h[i] & 0x0f];
    }
    return out;
}

void Hasher::update(const void* data, size_t size) noexcept {
    ctx_.update(std::span(static_cast<const std::byte*>(data), size));
}

Hash Hasher::finish() noexcept { return std::bit_cast<Hash>(ctx_.finish()); }

Hash sha256(const void* data, size_t size) {
    Hasher h;
    h.update(data, size);
    return h.finish();
}

std::optional<Hash> sha256_file(const std::string& path) {
    auto in = degitx::sys::File::open(to_utf8_path(path), degitx::sys::OpenMode::read);
    if (!in) return std::nullopt;

    // 256 KiB streaming window: large enough to amortise syscalls, small enough
    // to keep memory flat regardless of file size.
    std::vector<std::byte> buf(256 * 1024);
    Hasher h;
    for (;;) {
        // A read may come back short before the end; only 0 means the end. An
        // error is not the end: the digest of half a file names nothing.
        const auto n = in->read(buf);
        if (!n) return std::nullopt;
        if (*n == 0) break;
        h.update(buf.data(), *n);
    }
    return h.finish();
}

} // namespace rasync
