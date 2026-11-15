//
// Created by hashir on 11/13/26.
//

#include "watcher.h"
// watcher.cpp - implementation of Watcher
//
// both save styles:
//   - in-place write          -> IN_CLOSE_WRITE
//   - write temp + rename     -> IN_MOVED_TO


#include <sys/inotify.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <unordered_set>

namespace {

bool all_digits(const std::string &s) {
    return !s.empty() &&
           std::all_of(s.begin(), s.end(),
                       [](unsigned char c) { return std::isdigit(c); });
}

// True for files that editors create as scratch/bookkeeping, not real saves.
bool is_editor_noise(const std::string &name) {
    if (name.empty()) return true;

    // Vim / nvim swap files: .file.swp, .file.swo, .file.swx, .file.swpx
    if (name[0] == '.' &&
        (name.ends_with(".swp") || name.ends_with(".swo") ||
         name.ends_with(".swx") || name.ends_with(".swpx")))
        return true;

    // Backup files: file~
    if (name.ends_with("~")) return true;

    // Vim's "can I write to this directory?" probe file (4913, 5036, ...)
    if (all_digits(name)) return true;

    // Emacs lock files (.#file) and autosave files (#file#)
    if (name.starts_with(".#")) return true;
    if (name.size() > 2 && name.front() == '#' && name.back() == '#')
        return true;

    // Generic temp files
    if (name.ends_with(".tmp") || name.ends_with(".temp")) return true;

    return false;
}

}  // namespace

Watcher::Watcher(const std::filesystem::path &dirPath) : rootDir(dirPath) {
    // Non-blocking so getEvents() can never hang inside read().
    fd_ = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
    if (fd_ < 0)
        throw std::runtime_error(std::string("inotify_init1 failed: ") +
                                 std::strerror(errno));

    //    IN_CLOSE_WRITE: a file opened for writing was closed (in-place save)
    //    IN_MOVED_TO:    a file was renamed into the directory (atomic save)
    wd_ = inotify_add_watch(fd_, rootDir.c_str(), IN_CLOSE_WRITE | IN_MOVED_TO);
    if (wd_ < 0) {
        int err = errno;
        close(fd_);
        fd_ = -1;
        throw std::runtime_error("Failed to watch '" + rootDir +
                                 "': " + std::strerror(err));
    }
}

Watcher::~Watcher() {
    if (fd_ >= 0) {
        if (wd_ >= 0) inotify_rm_watch(fd_, wd_);
        close(fd_);
    }
}

bool Watcher::overflowed() {
    bool was = overflowed_;
    overflowed_ = false;
    return was;
}

std::vector<std::filesystem::path> Watcher::getEvents() {
    std::vector<std::filesystem::path> result;
    std::unordered_set<std::string> seen;

    // Aligned buffer, as required for reading struct inotify_event safely.
    alignas(struct inotify_event) char buffer[16 * 1024];

    // Drain everything the kernel has queued since the last call.
    while (true) {
        ssize_t length = read(fd_, buffer, sizeof(buffer));
        if (length < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;  // drained
            if (errno == EINTR) continue;
            throw std::runtime_error(std::string("inotify read failed: ") +
                                     std::strerror(errno));
        }
        if (length == 0) break;

        for (char *p = buffer; p < buffer + length;) {
            auto *event = reinterpret_cast<struct inotify_event *>(p);
            p += sizeof(struct inotify_event) + event->len;

            if (event->mask & IN_Q_OVERFLOW) {
                overflowed_ = true;
                continue;
            }
            if (event->mask & IN_IGNORED)
                throw std::runtime_error(
                    "Watch on '" + rootDir+
                    "' was removed (directory deleted or unmounted)");
            if (event->mask & IN_ISDIR) continue;  // only care about files
            if (event->len == 0) continue;         // no filename

            std::string name(event->name);  // null-terminated, padded
            if (is_editor_noise(name)) continue;

            if (seen.insert(name).second) result.push_back(std::move(name));
        }
    }

    return result;
}