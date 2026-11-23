#include "core/PeerMan.h"
#include "core/rootmgr.h"
#include "network/net.hpp"
#include "network/peer.hpp"

#include <iostream>
#include <unordered_map>
#include <vector>

std::filesystem::path root_dir{"test"};

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  NetworkManger nMan{argv[1]};
  RootMGR       rootSyncer{"test"};

  std::unordered_map<std::string, PeerMan> peerManagers;

  while (1) {
    // Find, broadcast, add, manage peers
    nMan.handleNetwork();

    // Send prev files to new peers
    nMan.sendAllToNew(rootSyncer.AllChanges());

    // Create PeerMan for new peers
    std::vector<PeerInfo> peers{nMan.getPeers()};

    for (PeerInfo &peer : peers) {
      if (!peerManagers.count(peer.name)) {
        peerManagers.insert({peer.name, PeerMan{peer.name}});
      }
    }

    // Get change queue from RootMGR
    std::vector<Change> changeQueue{rootSyncer.changes()};

    // Send the changes
    nMan.sendChanges(changeQueue);

    // Receive & apply Changes from other peers
    for (PeerInfo &peer : peers) {
      std::vector<Change> incomingChanges{nMan.getChanges(peer.id)};

      std::vector<std::string> mismatches{
      peerManagers.at(peer.name).applyChanges(incomingChanges)};

      nMan.sendRequests(mismatches, peer.id);
      std::vector<std::string> incomingReqs{nMan.getRequests(peer.id)};

      // Send the Changes that are requested
      nMan.sendChanges(rootSyncer.ReqChanges(incomingReqs), peer.id);

      if (incomingReqs.size()) {
        std::cout << "Peer (" << peer.name << ") requested some files !!\n";

        int ctr{};

        for (auto &name : incomingReqs)
          std::cout << "[" << ++ctr << "] : " << name << "\n";
      }
    }
  }

  return 0;
}
