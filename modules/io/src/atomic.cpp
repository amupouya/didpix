#if !defined(_WIN32) && !defined(_FILE_OFFSET_BITS)
#define _FILE_OFFSET_BITS 64
#endif
#include <didpix/io/atomic.hpp>
#include <algorithm>
#include <exception>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>
#include <memory>
#else
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#endif

namespace didpix::io {

namespace {

namespace fs = std::filesystem;

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

[[noreturn]] void fail(const char *operation) {
#ifdef _WIN32
    throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), operation);
#else
    throw std::system_error(errno, std::generic_category(), operation);
#endif
}

// Own only names successfully reserved with exclusive creation. Cleanup
// runs on every exception, including errors raised inside user producers.
class Pending {
public:
    Pending() = default;
    Pending(const Pending &) = delete;
    Pending &operator=(const Pending &) = delete;

    ~Pending() {
#ifdef _WIN32
        if (file_ != INVALID_HANDLE_VALUE) {
            CloseHandle(file_);
        }
        if (owned_) {
            DeleteFileW(temp_.c_str());
        }
#else
        if (file_ >= 0) {
            ::close(file_);
        }
        if (owned_) {
            ::unlinkat(dir_, temp_.c_str(), 0);
        }
        if (dir_ >= 0) {
            ::close(dir_);
        }
#endif
    }

    void open(const fs::path &path) {
        const auto leaf = path.filename();
        if (leaf.empty() || leaf == "." || leaf == ".." ||
            path.native().find(fs::path::value_type{}) != fs::path::string_type::npos) {
            throw std::invalid_argument("Invalid output path");
        }
#ifdef _WIN32
        if (leaf.native().find(L':') != std::wstring::npos) {
            throw std::invalid_argument("Invalid output filename");
        }
        target_ = fs::absolute(path);
        const auto parent = target_.parent_path();
#else
        // Keep the directory fixed even if the caller changes working directory.
        target_ = leaf;
        const auto parent = path.has_parent_path() ? path.parent_path() : fs::path(".");
        dir_ = ::open(parent.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        if (dir_ < 0) {
            fail("Open output directory");
        }
#endif
        std::random_device random;
        for (int attempt = 0; attempt < 32; ++attempt) {
            const fs::path name =
                ".didpix-" + std::to_string(random()) + "-" + std::to_string(random()) + ".tmp";
            if (name == leaf) {
                continue;
            }
#ifdef _WIN32
            temp_ = parent / name;
            file_ = CreateFileW(temp_.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file_ == INVALID_HANDLE_VALUE) {
                if (GetLastError() == ERROR_FILE_EXISTS) {
                    continue;
                }
                fail("Create staging file");
            }
#else
            temp_ = name;
            file_ = ::openat(dir_, temp_.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
            if (file_ < 0) {
                if (errno == EEXIST) {
                    continue;
                }
                fail("Create staging file");
            }
#endif
            owned_ = true;
            return;
        }
        throw std::system_error(std::make_error_code(std::errc::file_exists),
                                "Cannot reserve staging name");
    }

    void append(std::span<const std::byte> bytes, const std::stop_token &stop) {
        while (!bytes.empty()) {
            checkpoint(stop);
            const auto count = std::min<std::size_t>(bytes.size(), 1u << 20);
#ifdef _WIN32
            DWORD written = 0;
            if (!WriteFile(file_, bytes.data(), static_cast<DWORD>(count), &written, nullptr)) {
                fail("Write staging file");
            }
#else
            const auto written = ::write(file_, bytes.data(), count);
            if (written < 0) {
                if (errno == EINTR) {
                    continue;
                }
                fail("Write staging file");
            }
#endif
            if (!written) {
                throw std::system_error(std::make_error_code(std::errc::io_error),
                                        "Write made no progress");
            }
            bytes = bytes.subspan(static_cast<std::size_t>(written));
        }
    }

    void publish(Publish mode, const std::stop_token &stop) {
        checkpoint(stop);
#ifdef _WIN32
        if (!FlushFileBuffers(file_)) {
            fail("Flush staging file");
        }
        const auto success = CloseHandle(file_);
        file_ = INVALID_HANDLE_VALUE;
        if (!success) {
            fail("Close staging file");
        }
        checkpoint(stop);
        const DWORD flags = mode == Publish::replace ? MOVEFILE_REPLACE_EXISTING : 0;
        if (!MoveFileExW(temp_.c_str(), target_.c_str(), flags)) {
#ifdef FILE_RENAME_FLAG_POSIX_SEMANTICS
            const auto error = GetLastError();
            if (mode == Publish::replace &&
                (error == ERROR_ACCESS_DENIED || error == ERROR_SHARING_VIOLATION)) {
                replace_open_target(stop);
            } else {
                fail("Publish output");
            }
#else
            fail("Publish output");
#endif
        }
        owned_ = false;
#else
        while (::fsync(file_) < 0) {
            if (errno != EINTR) {
                fail("Flush staging file");
            }
            checkpoint(stop);
        }
        const int result = ::close(file_);
        file_ = -1;
        if (result < 0) {
            fail("Close staging file");
        }
        checkpoint(stop);
        if (mode == Publish::create) {
            // linkat fails atomically on an existing destination, including a
            // dangling symlink. The destructor unlinks only our temporary name.
            if (::linkat(dir_, temp_.c_str(), dir_, target_.c_str(), 0) < 0) {
                fail("Create output");
            }
        } else {
            if (::renameat(dir_, temp_.c_str(), dir_, target_.c_str()) < 0) {
                fail("Replace output");
            }
            owned_ = false;
        }
#endif
    }

private:
    fs::path temp_, target_;
    bool owned_ = false;
#ifdef _WIN32
    HANDLE file_ = INVALID_HANDLE_VALUE;

#ifdef FILE_RENAME_FLAG_POSIX_SEMANTICS
    // MoveFileExW can reject an existing open destination even with delete
    // sharing. POSIX rename keeps previous readers attached to the old file
    // while publishing the new name atomically, without unlinking it first.
    void replace_open_target(const std::stop_token &stop) {
        const auto bytes = target_.native().size() * sizeof(wchar_t);
        if (bytes > MAXDWORD - sizeof(FILE_RENAME_INFO)) {
            throw std::length_error("Output path too long");
        }
        const auto size = static_cast<DWORD>(sizeof(FILE_RENAME_INFO) + bytes);
        auto storage = std::make_unique<std::byte[]>(size);
        auto &info = *reinterpret_cast<FILE_RENAME_INFO *>(storage.get());
        info.Flags = FILE_RENAME_FLAG_REPLACE_IF_EXISTS | FILE_RENAME_FLAG_POSIX_SEMANTICS;
        info.RootDirectory = nullptr;
        info.FileNameLength = static_cast<DWORD>(bytes);
        std::memcpy(info.FileName, target_.c_str(), bytes);

        file_ = CreateFileW(temp_.c_str(), DELETE,
                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file_ == INVALID_HANDLE_VALUE) {
            fail("Reopen staging file for rename");
        }
        checkpoint(stop);
        if (!SetFileInformationByHandle(file_, FileRenameInfoEx, &info, size)) {
            fail("Replace open output");
        }
    }
#endif
#else
    int dir_ = -1, file_ = -1;
#endif
};

} // namespace

std::uint64_t atomic(const fs::path &path, std::uint64_t limit, const Producer &produce,
                     Publish mode, const std::stop_token &stop) {
    if (!produce || (mode != Publish::create && mode != Publish::replace)) {
        throw std::invalid_argument("Invalid output request");
    }
    checkpoint(stop);
    Pending pending;
    pending.open(path);
    std::uint64_t total = 0;
    std::exception_ptr failure;
    produce([&](std::span<const std::byte> bytes) {
        if (failure) {
            std::rethrow_exception(failure);
        }
        try {
            if (bytes.size() > limit - total) {
                throw std::length_error("Output byte budget exceeded");
            }
            pending.append(bytes, stop);
            total += bytes.size();
        } catch (...) {
            // A producer catching a failed write cannot publish a valid-looking prefix.
            failure = std::current_exception();
            throw;
        }
    });
    if (failure) {
        std::rethrow_exception(failure);
    }
    pending.publish(mode, stop);
    return total;
}

void save(const fs::path &path, std::span<const std::byte> bytes, Publish mode,
          const std::stop_token &stop) {
    atomic(path, bytes.size(), [&](const Sink &sink) { sink(bytes); }, mode, stop);
}

} // namespace didpix::io
