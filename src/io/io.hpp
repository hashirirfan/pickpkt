#pragma once

#include "../network/peer.hpp"

#include <filesystem>
#include <string>
#include <vector>

extern std::filesystem::path root_dir;

namespace IO {
std::vector<std::string> getFileList(const std::filesystem::path &folder);
std::string              getFileData(const std::string &path);

unsigned int readNodeID();
void         writeNodeID(unsigned int node_id);

void writePeerInfo(const std::vector<PeerInfo> &peers);
void readPeerInfo(std::vector<PeerInfo> &peers);

// For your own files
std::vector<std::string> getRootFiles();
std::string              getRootFile(const std::string &filename);
void writeRootFile(const std::string &filename, const std::string &data);

// For other peers' files
std::vector<std::string> getPeerFiles(const std::string &peer);
std::string getPeerFile(const std::string &peer, const std::string &filename);
void        writePeerFile(const std::string &peer, const std::string &filename,
                          const std::string &data);

}; // namespace IO
