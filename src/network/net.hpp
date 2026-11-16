#pragma once

#include "connmgr.hpp"
#include "finder.hpp"
#include "peer.hpp"
#include <vector>

enum class ChangeKind : char { FULL, PATCH };
struct Change {
  ChangeKind  kind;
  uint32_t    hash;
  std::string file_name;
  std::string payload_bytes;
};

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
