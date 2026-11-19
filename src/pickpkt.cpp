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
  RootMGR       rootSyncer{"/home/abdurehman/Projects/pickpkt/test"};

  std::unordered_map<std::string, PeerMan> peerManagers;

  while (1) {
    // Find, broadcast, add, manage peers
    nMan.handleNetwork();

    // Create PeerMan for new peers
    std::vector<PeerInfo> peers{nMan.getPeers()};

    for (PeerInfo &peer : peers) {
      if (!peerManagers.count(peer.name)) {
        peerManagers.insert({peer.name, PeerMan{peer.name}});
      }
    }

    // Get change queue from RootMGR
    rootSyncer.update();
    std::vector<Change> changeQueue{rootSyncer.changes()};
    std::cout << "Got " << changeQueue.size() << " changes !!\n";

    // Send the changes
    nMan.sendChanges(changeQueue);

    // Receive & apply Changes from other peers
    for (PeerInfo &peer : peers) {
      std::vector<Change> incomingChanges{nMan.getChanges(peer.id)};

      for (Change &change : incomingChanges)
        peerManagers.at(peer.name).updateChange(change);
    }
  }

  return 0;
}
