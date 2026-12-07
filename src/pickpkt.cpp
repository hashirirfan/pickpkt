#include "core/PeerMan.h"
#include "core/rootmgr.h"
#include "io/io.hpp"
#include "network/net.hpp"
#include "network/peer.hpp"
#include "ui/ui.hpp"

#include <chrono>
#include <iostream>
#include <sys/wait.h>
#include <unordered_map>
#include <vector>

std::filesystem::path root_dir{"."};

void handleInterface() {
  UI           window;
  unsigned int prevPeersCount{};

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

  while (window.run()) {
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
  }

  window.shutdown();
  exit(0);
}

void childExit([[maybe_unused]] int sig) {
  waitpid(-1, nullptr, WNOHANG);
  std::cout << "Window closed, quiting !!\n";
  _exit(0);
}

int main() {

  // Asking user for node name and folder path
  Dialog dialog;
  dialog.initialize();

  while (dialog.run()) {
  }

  root_dir         = dialog.getDirectoryPath();
  std::string name = dialog.getDeviceName();

  dialog.shutdown();

  if (!std::filesystem::exists(root_dir) || !name.size())
    return 1;

  // End the program when child process is terminated
  struct sigaction sa{};
  sa.sa_handler = childExit;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_NOCLDSTOP;

  sigaction(SIGCHLD, &sa, nullptr);

  // Create child process for raven window
  int pid = fork();

  if (pid == 0) { // Child process
    handleInterface();
  }

  NetworkManger nMan{name};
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
