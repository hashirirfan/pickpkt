#include "io.hpp"
#include "../core/File.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

extern std::filesystem::path root_dir;

namespace IO {
inline std::filesystem::path infoPath() { return root_dir / ".pickpkt/info"; };
inline std::filesystem::path nodePath() {
  return root_dir / ".pickpkt" / "node";
};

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

void writeNodeID(unsigned int node_id) {
  std::stringstream stream;
  stream << node_id;
  file_helpers::writeAtomic(nodePath(), stream.str());
}

unsigned int readNodeID() { // Read node id from file, 0 upon failure
  unsigned int id{};

  try {
    id = stoul(getFileData(nodePath()));
  } catch (std::runtime_error &err) {
  }

  return id;
}

void writeFileData(const std::string &path, const std::string &data) {
  file_helpers::writeAtomic(path, data);
}

void writePeerInfo(const std::vector<PeerInfo> &peers) {
  std::stringstream info;

  for (const PeerInfo &p : peers) {
    info << p.id << "\n";
    info << p.name << "\n";
    info << p.address << "\n";
    info << (int)p.isActive << "\n";
  }

  writeFileData(infoPath(), info.str());
}

void readPeerInfo(std::vector<PeerInfo> &peers) {
  // Try to read the peer info
  std::string data{};
  try {
    data = getFileData(infoPath());
  } catch (std::runtime_error &err) {
    std::cout << "Error: peerinfo file has not been created yet !!\n";
    return;
  }

  std::stringstream info{data};

  PeerInfo temp;
  bool     complete{false};

  char buff[128];
  int  lineCtr{};

  while (info.getline(buff, 128, '\n')) {
    switch (lineCtr) {
    case 0:
      temp.id = std::stoul(buff);
      break;
    case 1:
      temp.name = buff;
      break;
    case 2:
      temp.address = buff;
      break;
    case 3:
      temp.isActive = (std::stol(buff) == 1);
      complete      = true;
      break;
    }

    if (complete) {
      peers.push_back(temp);
      complete = false;
    }

    lineCtr = (lineCtr + 1) % 4;
  }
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
