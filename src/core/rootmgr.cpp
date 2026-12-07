#include "rootmgr.h"
#include "File.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <system_error>
#include <vector>

RootMGR::RootMGR(const std::filesystem::path &path)
    : root_dir_path(path), watcher(path) {
  initRoot();
  // initialising to the current state of rootdir
}

void RootMGR::initRoot() {
  std::error_code ec;
  if (!std::filesystem::is_directory(root_dir_path, ec))
    throw std::runtime_error("Not a directory: " + root_dir_path.string());

  if (!std::filesystem::is_directory(root_dir_path / ".pickpkt/self/", ec)) {
    std::filesystem::create_directory(root_dir_path / ".pickpkt/");
    std::filesystem::create_directory(root_dir_path / ".pickpkt/self");
  }
  scanDirectory();
}

// NOTE: directory_iterator is NON-recursive, for now
void RootMGR::scanDirectory() {
  std::error_code ec;
  for (const auto &entry :
       std::filesystem::directory_iterator(root_dir_path, ec)) {
    std::error_code entry_ec;
    if (!entry.is_regular_file(entry_ec))
      continue; // skip dirs
    getOrCreate(entry.path());
  }
  if (ec)
    throw std::runtime_error("Failed to read " + root_dir_path.string() + ": " +
                             ec.message());
}

bool RootMGR::contains(const std::filesystem::path &path) const {
  return std::any_of(
  file_Queue.begin(), file_Queue.end(),
  [&](const std::unique_ptr<File> &f) { return f->getPath() == path; });
}

void RootMGR::addIfNew(const std::filesystem::path &path) {
  if (contains(path))
    return;

  // The file may have vanished since the event fired.
  std::error_code ec;
  if (!std::filesystem::is_regular_file(path, ec))
    return;

  auto file = File::create(path);
  if (file)
    file_Queue.push_back(std::move(file));
}

void RootMGR::update() {
  std::vector<std::filesystem::path> targets;
  auto addTarget = [&](const std::filesystem::path &p) {
    if (std::find(targets.begin(), targets.end(), p) == targets.end())
      targets.push_back(p);
  };

  for (const std::filesystem::path &name : watcher.getEvents()) {
    addTarget(root_dir_path / name);
  }

  // Lost events: any file might have changed, so check them all.
  if (watcher.overflowed()) {
    std::error_code ec;
    for (const auto &entry :
         std::filesystem::directory_iterator(root_dir_path, ec)) {
      std::error_code entry_ec;
      if (entry.is_regular_file(entry_ec))
        addTarget(entry.path());
    }
  }

  for (const auto &path : targets) {
    addIfNew(path);
    File *file = getOrCreate(path); // new file => created and appended here
    if (!file) {
      std::cout << "We are ignoring this event !!\n";
      continue; // vanished before we got to it
    }

    try {
      Change c = file->getChange(true);
      if (c.kind == ChangeKind::PATCH && c.payload_bytes.empty())
        continue; // no-op patch
      ChangeQueue.push_back(std::move(c));
      std::cout << "Added change: " << path.filename() << " to queue !!\n";
    } catch (const std::runtime_error &err) {
      std::cout << "Runtime Error: " << err.what() << "\n";
      // readRaw() failed (file deleted/unreadable mid-update): skip it
    }
  }
}

std::filesystem::path RootMGR::defaultRootDirPath() {
  const char *home = std::getenv("HOME");
  return std::filesystem::path(home ? home : ".") / "Desktop" / "Lab";
}

// // void RootMGR::updateQueue() {
//     std::vector<std::filesystem::path> temp = watcher.getEvents();
//     for (const auto& entry : temp) {
//
// //     }
// //
// }

File *RootMGR::getOrCreate(const std::filesystem::path &path,
                           const bool                   fetchOnly) {
  for (const auto &f : file_Queue)
    if (f->getPath() == path) {
      File *file = f.get();

      if (!file)
        std::cout << "Nullptr cuz of unique_ptr !!\n";
      return file;
    }

  if (fetchOnly) { // in case of MISMATCH request
    std::cout << "Returned nullptr due to fetchOnly !!\n";
    return nullptr;
  }
  std::error_code ec;
  if (!std::filesystem::is_regular_file(path, ec))
    return nullptr;

  auto file = File::create(path);
  if (!file)
    return nullptr;

  file_Queue.push_back(std::move(file));
  return file_Queue.back().get();
}

const std::vector<Change> RootMGR::ReqChanges(std::vector<std::string> &files) {
  std::vector<Change> changes;
  for (const auto &f : files) {
    if (File *temp = getOrCreate(root_dir / f))
      changes.push_back(temp->getChange(false));
    else {
      std::cout
      << "Some error occured while preparing ChangeQueue for incomingReqs !!\n";
    }
  }
  return changes;
}

const std::vector<Change> RootMGR::changes() {
  update();
  std::vector<Change> temp = ChangeQueue;
  ChangeQueue.clear();
  return temp;
}

std::vector<Change> RootMGR::AllChanges() const {
  std::vector<Change> changes;
  for (const auto &f : file_Queue) {
    changes.push_back(f->getChange(false));
  }
  return changes;
}
