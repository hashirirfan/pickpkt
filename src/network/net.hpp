#pragma once

#include "connmgr.hpp"
#include "finder.hpp"
#include "peer.hpp"
#include "sock.hpp"
#include <chrono>
#include <vector>

#define UDP_PORT "7050"
#define TCP_PORT "7040"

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
  bool anyNewPeer() const;

  // Both funcs also request the peer to parse its buffer
  std::vector<Change>      getChanges(unsigned int peer_id);
  std::vector<std::string> getRequests(unsigned int peer_id);

private:
  unsigned int      node_id; // To identify each device
  std::string       node_name;
  DGramSocket       broadcastSock{POLLOUT};
  Finder            peerLocator{UDP_PORT};
  ConnectionManager tcpMan{TCP_PORT};

  std::chrono::steady_clock::time_point lastPing; // when last ping was sent

  void announcePresence();

  std::string encodeChange(const Change &c);
};
