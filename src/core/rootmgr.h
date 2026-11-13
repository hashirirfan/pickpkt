//
// Created by hashir on 11/13/26.
//

#ifndef PICKPKT_ROOTMGR_H
#define PICKPKT_ROOTMGR_H
#include <filesystem>
#include "File.h"
#include <map>
#include <queue>


class RootMGR {
private:
    static std::map<std::string, std::unique_ptr<File>> file_Queue;  // destroyed at program exit
    //watcher object goes here <---
    //data queue should go here... <---
    std::filesystem::path root_dir_path;
void     initRoot();
public:
 RootMGR(const std::filesystem::path& path = defaultRootDirPath());    //initialise the vector of Files
    static std::filesystem::path defaultRootDirPath();
};


#endif //PICKPKT_ROOTMGR_H
