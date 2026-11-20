#pragma once

#include "finder.hpp"
#include "peer.hpp"
#include "sock.hpp"

// Creates TCP connection for each peer-pair
class ConnectionManager {
public:
  ConnectionManager(std::string port = "7040");

  bool acceptCon(PeerManager &mgr, Finder &idMap, unsigned int id);
  bool sendRequest(PeerInfo peer, PeerManager &mgr);

private:
  Socket sock;
};
