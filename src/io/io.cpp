#include "io.hpp"
#include "../core/File.h"

#include <fstream>
#include <iostream>
#include <string>

extern std::filesystem::path root_dir;

namespace IO {

std::vector<std::string> getFileList(const std::filesystem::path &folder) {
  std::vector<std::string> fileList;

  std::error_code ec;
  for (const auto &entry : std::filesystem::directory_iterator(folder, ec)) {
    std::error_code entry_ec;
    if (!entry.is_regular_file(entry_ec))
      continue; // skip dirs

    fileList.push_back(entry.path().filename());
  }

  return fileList;
}

std::string getFileData(const std::string &path) {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    throw std::runtime_error("TextFile: cannot open " + path);
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

void writeFileData(const std::string &path, const std::string &data) {
  file_helpers::writeAtomic(path, data);
}

std::vector<std::string> getRootFiles() { return getFileList(root_dir); }

std::string getRootFile(const std::string &filename) {
  return getFileData(root_dir / filename);
}

void writeRootFile(const std::string &filename, const std::string &data) {
  return writeFileData(root_dir / filename, data);
}

inline static std::filesystem::path getPeerPath(const std::string &peer) {
  return root_dir / ".pickpkt/peers" / peer;
}

std::vector<std::string> getPeerFiles(const std::string &peer) {
  return getFileList(getPeerPath(peer));
}

std::string getPeerFile(const std::string &peer, const std::string &filename) {
  return getFileData(getPeerPath(peer) / filename);
}

void writePeerFile(const std::string &peer, const std::string &filename,
                   const std::string &data) {
  return writeFileData(getPeerPath(peer) / filename, data);
}

}; // namespace IO
