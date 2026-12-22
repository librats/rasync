#pragma once

/**
 * @file hash.h
 * @brief Content hashing (SHA-256) for files and byte buffers.
 *
 * A file's identity in rasync is the SHA-256 of its contents. Two files with the
 * same hash are considered identical, which is what lets the diff engine skip
 * transfers, detect renames, and recognise already-converged files. Hashing a
 * file streams it in blocks so an arbitrarily large file costs O(1) memory.
 *
 * The implementation is libdegitx's SHA-256, which librats is built on and its
 * FileTransfer subsystem verifies transfers with, so rasync adds no crypto code.
 */

#include <array>
#include <cstdint>
#include <optional>
#include <string>

#include <degitx/crypto/sha256.hpp>

namespace rasync {

using Hash = std::array<uint8_t, 32>;

/// Lowercase hex (64 chars) of a hash.
std::string to_hex(const Hash& h);

/// SHA-256 of an in-memory buffer.
Hash sha256(const void* data, size_t size);
inline Hash sha256(const std::string& s) { return sha256(s.data(), s.size()); }

/// SHA-256 of a message that arrives in pieces: any split gives the same digest.
class Hasher {
public:
    void update(const void* data, size_t size) noexcept;
    /// The digest of everything fed so far; the object then starts a new message.
    Hash finish() noexcept;

private:
    degitx::crypto::Sha256 ctx_;
};

/// SHA-256 of a file's contents, streamed. nullopt if the file cannot be read.
std::optional<Hash> sha256_file(const std::string& path);

} // namespace rasync
