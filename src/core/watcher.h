#ifndef PICKPKT_WATCHER_H
#define PICKPKT_WATCHER_H

#include <filesystem>
#include <string>
#include <vector>
using namespace std;

class Watcher {

public:
    /* Throws std::runtime_error if inotify can't be initialised
     * or directory can't be watched.*/
    explicit Watcher(const std::filesystem::path &dirPath);
    ~Watcher();

    // NOTE:: don't remove these two LINES!!!!,
    Watcher(const Watcher &) = delete;
    Watcher &operator=(const Watcher &) = delete;

    //return paths of each file that's been modified
    std::vector<std::filesystem::path> getEvents();

    //return true if queue overflowed between two read cycles
    bool overflowed();

    // The inotify fd, in case the caller wants to poll()/select() on it
    int fd() const { return fd_; }

private:
    std::string rootDir;
    int fd_ = -1;
    int wd_ = -1;
    bool overflowed_ = false;
};


#endif //PICKPKT_WATCHER_H
