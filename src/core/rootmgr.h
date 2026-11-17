//
// Created by hashir on 11/13/26.
//

#ifndef PICKPKT_ROOTMGR_H
#define PICKPKT_ROOTMGR_H
#include <filesystem>
#include <memory>
#include <vector>

#include "File.h"
#include "watcher.h"


class RootMGR {
private:
    // NOTE: members are initialised in declaration order, so root_dir_path
    // must be declared BEFORE watcher (the watcher is built from it).
    std::filesystem::path root_dir_path;
    Watcher watcher;
    std::vector<std::unique_ptr<File>> file_Queue;
    std::vector<Change> ChangeQueue;

    void initRoot();
    void scanDirectory();
    bool contains(const std::filesystem::path& path) const;
    void addIfNew(const std::filesystem::path& path);
    File* getOrCreate(const std::filesystem::path&,const bool fetchOnly = false );  // existing, newly created, or nullptr


public:
    RootMGR(const std::filesystem::path& path = defaultRootDirPath());
    static std::filesystem::path defaultRootDirPath();

    // Poll the watcher; any saved file that isn't in file_Queue yet is
    // created and appended. Rescans the directory if the kernel queue
    // overflowed. Returns how many files were added.
    void update();
//    void updateQueue();
    const std::vector<Change>& changes() const { return ChangeQueue; }
    const std::vector<Change>& ReqChanges(std::vector <std::string> files  );

    const std::vector<std::unique_ptr<File>>& files() const { return file_Queue; }
};
#endif //PICKPKT_ROOTMGR_H
