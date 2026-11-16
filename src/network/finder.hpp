#pragma once

#include "peer.hpp"
#include "sock.hpp"

#include <unordered_map>

// UDP listener to locate peers on network
class Finder {
public:
  Finder(std::string port);
  std::unordered_map<unsigned int, PeerInfo> findOthers(unsigned int myID);

private:
  Socket sock;

  PeerInfo extractInfo(std::string token, sockaddr_storage addr);
};
