#ifndef PICKPKT_ROOTMGR_H
#define PICKPKT_ROOTMGR_H
#include <filesystem>
#include <memory>
#include <vector>

#include "File.h"
#include "watcher.h"

class RootMGR {
private:
  //<data members>
  std::filesystem::path root_dir_path;
  Watcher watcher;
  std::vector<std::unique_ptr<File>> file_Queue;
  std::vector<Change> ChangeQueue;

    //<private> functions
  void initRoot();
  void scanDirectory();
  bool contains(const std::filesystem::path &path) const;
  void addIfNew(const std::filesystem::path &path);
  File *getOrCreate(
      const std::filesystem::path &,
      const bool fetchOnly = false); // existing, newly created, or nullptr

public:
  RootMGR(const std::filesystem::path &path = defaultRootDirPath()); //construct a Root Manager at the given path
  static std::filesystem::path defaultRootDirPath();

  void update(); // call the wather's getEvents() to get a list of changed files, and run getChange() on them,
  const std::vector<Change> changes(); //return changeQueue vector being updated by update()
  const std::vector<Change> ReqChanges(std::vector<std::string> &); // return change for a specific file as per the request of network
 std::vector<Change> AllChanges() const ;

  const std::vector<std::unique_ptr<File>> &files() const { return file_Queue; }
};
#endif // PICKPKT_ROOTMGR_H
