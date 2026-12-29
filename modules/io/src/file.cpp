#if !defined(_WIN32) && !defined(_FILE_OFFSET_BITS)
#define _FILE_OFFSET_BITS 64
#endif
#include <didpix/io/file.hpp>
#include <algorithm>
#include <stdexcept>
#include <system_error>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace didpix::io {

namespace {

#ifdef _WIN32
[[noreturn]] void fail(const char *operation) {
    throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), operation);
}
#else
[[noreturn]] void fail(const char *operation) {
    throw std::system_error(errno, std::generic_category(), operation);
}

static_assert(sizeof(off_t) >= 8, "DidPix requires 64-bit file offsets");
#endif

} // namespace

struct File::State {
    std::uint64_t size = 0;
#ifdef _WIN32
    HANDLE handle = INVALID_HANDLE_VALUE;

    ~State() {
        if (handle != INVALID_HANDLE_VALUE) {
            CloseHandle(handle);
        }
    }
#else
    int fd = -1;

    ~State() {
        if (fd >= 0) {
            ::close(fd);
        }
    }
#endif
};

File::File(const std::filesystem::path &path) : state_(std::make_shared<State>()) {
    if (path.empty() || path.native().find(std::filesystem::path::value_type{}) !=
                            std::filesystem::path::string_type::npos) {
        throw std::invalid_argument("Invalid input path");
    }
#ifdef _WIN32
    auto &handle = state_->handle;
    handle = CreateFileW(path.c_str(), GENERIC_READ,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                         OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        fail("Open input");
    }
    if (GetFileType(handle) != FILE_TYPE_DISK) {
        throw std::invalid_argument("Expected regular file");
    }
    LARGE_INTEGER length{};
    if (!GetFileSizeEx(handle, &length)) {
        fail("Query input extent");
    }
    state_->size = static_cast<std::uint64_t>(length.QuadPart);
#else
    // Nonblocking open avoids waiting on a named pipe before checking its type.
    auto &fd = state_->fd;
    do {
        fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC | O_NONBLOCK);
    } while (fd < 0 && errno == EINTR);
    if (fd < 0) {
        fail("Open input");
    }
    struct stat info{};
    if (::fstat(fd, &info) < 0) {
        fail("Query input extent");
    }
    if (!S_ISREG(info.st_mode) || info.st_size < 0) {
        throw std::invalid_argument("Expected regular file");
    }
    state_->size = static_cast<std::uint64_t>(info.st_size);
#endif
}

std::uint64_t File::size() const {
    if (!state_) {
        throw std::logic_error("Empty file handle");
    }
    return state_->size;
}

std::size_t File::read_at(std::uint64_t offset, std::span<std::byte> out,
                          const std::stop_token &stop) const {
    const auto length = size();
    if (offset > length) {
        throw std::out_of_range("Read starts past end");
    }
    const auto count =
        static_cast<std::size_t>(std::min<std::uint64_t>(length - offset, out.size()));
    std::size_t done = 0;
#ifdef _WIN32
    // An event per call keeps simultaneous completions independent.
    struct Event {
        HANDLE handle = CreateEventW(nullptr, TRUE, FALSE, nullptr);

        ~Event() {
            if (handle) {
                CloseHandle(handle);
            }
        }
    } event;

    if (!event.handle) {
        fail("Create read event");
    }
#endif
    while (done < count) {
        if (stop.stop_requested()) {
            throw std::system_error(std::make_error_code(std::errc::operation_canceled));
        }
        // Both platforms read at explicit offsets, leaving any shared file
        // position untouched. Bound each call so cancellation can be observed.
        const auto request = std::min<std::size_t>(count - done, 1u << 20);
        const auto at = offset + done;
#ifdef _WIN32
        OVERLAPPED op{};
        op.Offset = static_cast<DWORD>(at);
        op.OffsetHigh = static_cast<DWORD>(at >> 32);
        op.hEvent = event.handle;
        DWORD n = 0;
        if (!ReadFile(state_->handle, out.data() + done, static_cast<DWORD>(request), nullptr,
                      &op) &&
            GetLastError() != ERROR_IO_PENDING) {
            fail("Read input");
        }
        if (!GetOverlappedResult(state_->handle, &op, &n, TRUE)) {
            fail("Complete input read");
        }
#else
        const auto n = ::pread(state_->fd, out.data() + done, request, static_cast<off_t>(at));
        if (n < 0) {
            if (errno != EINTR) {
                fail("Read input");
            }
            continue;
        }
#endif
        // The request was clipped to the extent captured at open. An early
        // EOF means the file shrank while this handle was in use.
        if (!n) {
            throw std::system_error(std::make_error_code(std::errc::io_error), "Input truncated");
        }
        done += static_cast<std::size_t>(n);
    }
    return done;
}

} // namespace didpix::io
