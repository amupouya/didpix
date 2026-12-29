#include <didpix/model/meta.hpp>
#include <openssl/evp.h>
#include <algorithm>
#include <charconv>
#include <system_error>

namespace didpix::model {
namespace {
void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

std::string digest_bytes(std::span<const std::byte> bytes, const EVP_MD *method,
                         std::stop_token stop) {
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(),
                                                                    EVP_MD_CTX_free);
    if (!context || EVP_DigestInit_ex(context.get(), method, nullptr) != 1) {
        throw std::runtime_error("Cannot initialize digest");
    }
    while (!bytes.empty()) {
        poll(stop);
        auto chunk = bytes.first(std::min<size_t>(bytes.size(), 1u << 20));
        if (EVP_DigestUpdate(context.get(), chunk.data(), chunk.size()) != 1) {
            throw std::runtime_error("Cannot update digest");
        }
        bytes = bytes.subspan(chunk.size());
    }
    unsigned char buffer[EVP_MAX_MD_SIZE];
    unsigned size = 0;
    if (EVP_DigestFinal_ex(context.get(), buffer, &size) != 1) {
        throw std::runtime_error("Cannot finalize digest");
    }
    constexpr char hex[] = "0123456789abcdef";
    std::string out;
    out.reserve(size * 2);
    for (unsigned i = 0; i < size; ++i) {
        out.push_back(hex[buffer[i] >> 4]);
        out.push_back(hex[buffer[i] & 15]);
    }
    return out;
}

uint64_t number(const Properties &fields, const char *key, uint64_t fallback) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        return fallback;
    }
    const auto &s = it->second;
    uint64_t value;
    const auto end = s.data() + s.size();
    auto parsed = std::from_chars(s.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument("Invalid external offset or length");
    }
    return value;
}

void check_location(std::string_view path) {
    if (path.find_first_of("\\:") != path.npos || path.find('\0') != path.npos) {
        throw std::invalid_argument("Invalid external location");
    }
    for (;;) {
        auto slash = path.find('/');
        const auto part = path.substr(0, slash);
        if (part.empty() || part == "." || part == "..") {
            throw std::invalid_argument("Expected relative weight location");
        }
        if (slash == path.npos) {
            break;
        }
        path.remove_prefix(slash + 1);
    }
}
} // namespace

Artifact::Artifact(io::Reader reader, size_t limit, std::stop_token stop) {
    poll(stop);
    bytes_ = reader.take(reader.remaining(), limit, stop);
    digest_ = digest_bytes(bytes_, EVP_sha256(), stop);
}

External external(std::string tensor, const Properties &fields, uint64_t bytes) {
    const auto location = fields.find("location");
    if (tensor.empty() || location == fields.end() || number(fields, "length", bytes) != bytes) {
        throw std::invalid_argument("Incomplete external tensor or incorrect byte count");
    }
    check_location(location->second);
    External result{std::move(tensor), location->second, {number(fields, "offset", 0), bytes}};
    if (auto it = fields.find("checksum"); it != fields.end()) {
        result.checksum = it->second;
        if (result.checksum.size() != 40 ||
            result.checksum.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) {
            throw std::invalid_argument("Malformed external checksum");
        }
        for (auto &c : result.checksum) {
            if (c >= 'A' && c <= 'F') {
                c += 'a' - 'A';
            }
        }
    }
    return result;
}

void verify(std::span<const External> manifest, const Files &files, std::stop_token stop) {
    poll(stop);
    Properties checked;
    for (const auto &entry : manifest) {
        poll(stop);
        check_location(entry.location);
        auto file = files.find(entry.location);
        if (file == files.end() || entry.range.end() > file->second.bytes().size()) {
            throw std::invalid_argument("Missing or short external weights");
        }
        if (!entry.checksum.empty()) {
            auto [it, fresh] = checked.try_emplace(entry.location);
            if (fresh) {
                it->second = digest_bytes(file->second.bytes(), EVP_sha1(), stop);
            }
            if (it->second != entry.checksum) {
                throw std::invalid_argument("External checksum mismatch");
            }
        }
    }
}
} // namespace didpix::model
