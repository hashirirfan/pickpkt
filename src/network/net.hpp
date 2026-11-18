#pragma once

#include "connmgr.hpp"
#include "finder.hpp"
#include "peer.hpp"
#include <vector>

class NetworkManger : public PeerManager {
public:
  NetworkManger(std::string name);

  void handleNetwork();

  bool send(unsigned int peer, std::string msg);
  void sendChanges(const std::vector<Change> &queue);

  std::vector<Change> recvChanges(unsigned int peer_id);

private:
  unsigned int      node_id; // To identify each device
  std::string       node_name;
  Finder            peerLocator{"7050"};
  ConnectionManager tcpMan{"7040"};

  void announcePresence();
};
