#pragma once

#include "connmgr.hpp"
#include "finder.hpp"
#include "peer.hpp"

class NetworkManger {
public:
  NetworkManger(std::string name);

  void handleNetwork();
  int  getPeerCount() const;

  bool send(unsigned int peer, std::string msg);

private:
  unsigned int      node_id; // To identify each device
  std::string       node_name;
  Finder            peerLocator{"7050"};
  ConnectionManager tcpMan{"7040"};
  PeerManager       peers;

  void announcePresence();
};
