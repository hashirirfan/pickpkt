#include "core/PeerMan.h"
#include "core/rootmgr.h"
#include "io/io.hpp"
#include "network/net.hpp"
#include "network/peer.hpp"
#include "ui/ui.cpp"

#include <chrono>
#include <unordered_map>
#include <vector>

std::filesystem::path root_dir{"test"};

void handleInterface() {
  UI  window;
  int prevPeersCount{};

  if (!window.initialize())
    exit(1);

  unsigned int nodeID{};
  while (!nodeID) {
    nodeID = IO::readNodeID();
  }

  std::stringstream id;
  id << fixed << setfill('0') << setw(6) << nodeID;
  window.set_node_id(id.str());

  std::chrono::steady_clock::time_point time{std::chrono::steady_clock::now()};

  while (1) {
    std::vector<PeerInfo> peers;
    IO::readPeerInfo(peers);

    if (peers.size() > prevPeersCount) {
      window.update_peers(peers);
      prevPeersCount = peers.size();
    }

    if (std::chrono::steady_clock::now() - time > std::chrono::seconds{2}) {
      window.refresh_local_files();
      window.refresh_last_peer_files();

      time = std::chrono::steady_clock::now();
    }

    window.run();
  }

  window.shutdown();
}

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  // Create a separate process for UI
  int pid = fork();

  if (pid == 0) { // Child process
    handleInterface();
  }

  NetworkManger nMan{argv[1]};
  RootMGR       rootSyncer{root_dir};

  std::unordered_map<std::string, PeerMan> peerManagers;

  while (1) {
    // Find, broadcast, add, manage peers
    nMan.handleNetwork();

    std::vector<PeerInfo> peers{nMan.getPeers()};
    IO::writePeerInfo(peers);

    // Send prev files to new peers
    if (nMan.anyNewPeer())
      nMan.sendAllToNew(rootSyncer.AllChanges());

    // Create PeerMan for new peers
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
    }
  }

  return 0;
}
