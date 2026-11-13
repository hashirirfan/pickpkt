//
// Created by hashir on 11/13/26.
//

#include "rootmgr.h"


RootMGR::RootMGR(const std::filesystem::path& path ) : root_dir_path(path) {
    rootInit();
    //initialising to the current state of rootdir
}


void RootMGR::initRoot() {
    std::error_code ec;
    if (!fs::is_directory(root_dir_path, ec))
        throw std::runtime_error("Not a directory: " + root_dir_path.string());

    // directory_iterator is NON-recursive: only direct children of root.
    for (const auto& entry : fs::directory_iterator(root_dir_path, ec)) {
        std::error_code entry_ec;
        if (!entry.is_regular_file(entry_ec)) continue;   // skip dirs, symlinks to dirs, sockets...

        auto file = File::create(entry.path());
        if (file) file_Queue.push_back(std::move(file));
    }
    if (ec)
        throw std::runtime_error("Failed to read " + root_dir_path.string() +
                                 ": " + ec.message());
}

 std::filesystem::path RootMGR::defaultRootDirPath(){
    const char* home = std::getenv("HOME");
    return std::filesystem::path(home ? home : ".") / "Desktop" / "Lab";
}