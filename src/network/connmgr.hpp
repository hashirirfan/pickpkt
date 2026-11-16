#pragma once

#include "peer.hpp"
#include "sock.hpp"

#include <unordered_map>

// Creates TCP connection for each peer-pair
class ConnectionManager {
public:
  ConnectionManager(std::string port = "7040");

  bool acceptCon(PeerManager                               &mgr,
                 std::unordered_map<unsigned int, PeerInfo> idMap);
  bool sendRequest(PeerInfo peer, PeerManager &mgr);

private:
  Socket sock;
};
