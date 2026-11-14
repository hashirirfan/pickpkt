//
// Created by hashir on 11/13/26.
//

#ifndef PICKPKT_WATCHER_H
#define PICKPKT_WATCHER_H

#include <filesystem>
#include <string>
#include <vector>
using namespace std;

class Watcher {

public:
    // Throws std::runtime_error if inotify can't be initialised or the
    // directory can't be watched.
    explicit Watcher(const std::filesystem::path &dirPath);
    ~Watcher();

    Watcher(const Watcher &) = delete;
    Watcher &operator=(const Watcher &) = delete;

    // Names (relative to the watched directory) of files saved since the
    // last call, in order of first appearance, without duplicates.
    // Throws std::runtime_error if the watch is lost (directory deleted or
    // unmounted) or reading the inotify fd fails.
    std::vector<std::filesystem::path> getEvents();

    // True if the kernel queue overflowed since the last call to this
    // function (some events were lost, so the caller should rescan the
    // directory). Reading it clears the flag.
    bool overflowed();

    // The inotify fd, in case the caller wants to poll()/select() on it
    // instead of sleeping between getEvents() calls.
    int fd() const { return fd_; }

private:
    std::string rootDir;
    int fd_ = -1;
    int wd_ = -1;
    bool overflowed_ = false;
};


#endif //PICKPKT_WATCHER_H
