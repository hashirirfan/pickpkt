#pragma once

#include "connmgr.hpp"
#include "finder.hpp"
#include "peer.hpp"
#include <chrono>
#include <vector>

class NetworkManger : public PeerManager {
public:
  NetworkManger(std::string name);

  void handleNetwork();

  bool send(unsigned int peer, std::string msg);
  void sendChanges(const std::vector<Change> &queue, unsigned int peer_id = 0);
  void
  sendRequests(const std::vector<std::string> &files,
               unsigned int peer_id); // Also has to know which peer to request
  void sendPings();                   // Send ping to everyone

  void sendAllToNew(const std::vector<Change> &queue);

  // Both funcs also request the peer to parse its buffer
  std::vector<Change>      getChanges(unsigned int peer_id);
  std::vector<std::string> getRequests(unsigned int peer_id);

private:
  unsigned int      node_id; // To identify each device
  std::string       node_name;
  Socket            broadcastSock{SOCK_DGRAM, POLLOUT};
  Finder            peerLocator{"7050"};
  ConnectionManager tcpMan{"7040"};

  std::chrono::steady_clock::time_point lastPing; // when last ping was sent

  void announcePresence();

  std::string encodeChange(const Change &c);
};
