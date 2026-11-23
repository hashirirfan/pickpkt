#pragma once

#include "../core/File.h"
#include "sock.hpp"

#include <chrono>
#include <stack>
#include <string>
#include <vector>

// For temp peer info handling
struct PeerInfo {
  unsigned int id;
  std::string  name;
  std::string  address;
  bool         isActive;
};

enum class PeerStatus : char { ACTIVE, STALE };

class Peer {
public:
  Peer(unsigned int id, std::string source, int fd, std::string addr);

  unsigned int             getID() const;
  std::string              getName() const;
  std::string              getAddress() const;
  std::vector<Change>      getChangeQueue() const;
  std::vector<std::string> getRequests() const;

  bool isActive() const;

  void checkStatus(); // whether peer is ACTIVE or STALE

  void reActivate(int newfd);
  void resetChangeQueue();
  void resetRequests();

  void updateBuff(); // Append the incoming data to buff
  void clearBuff(unsigned long int loc);
  void parseBuff(); // Responsible for the incoming data
  // including pings, MISMATCH requests, and Changes

  void        sendMsg(std::string msg);
  std::string recvMsg();

private:
  unsigned int peer_id;
  std::string  name;
  std::string  address;
  std::string  buff; // Buffer that stores the incoming data before processing
  std::vector<Change> incomingChangeQueue;
  std::vector<std::string>
  incomingRequests; // the MISMATCHs received from the peer

  std::chrono::steady_clock::time_point lastPing{
  std::chrono::steady_clock::now()}; // Time of last ping
  PeerStatus status{PeerStatus::ACTIVE};
  Socket     sock;

  void extractChange(Change &c, std::string &tempBuff,
                     unsigned long int &offset, unsigned long int totalBytes,
                     unsigned long dataBytes);
  void extractReq(std::string &name, std::string &tempBuff,
                  unsigned long int &offset, unsigned long int totalBytes);
};

// The base class for NetworkManager
class PeerManager {
public:
  void newPeer(unsigned int id, std::string source, int fd, std::string addr);

  bool isEmpty() const;
  void display();

  bool alreadyConnected(std::string ip);
  bool alreadyConnected(unsigned int id);

  std::vector<PeerInfo>     getPeers() const;
  int                       getPeerCount() const;
  std::vector<unsigned int> getPeerIDs() const;

  bool sendMessage(unsigned int peer_id, std::string msg);
  void recvMessage(unsigned int peer_id); // Updates the buff of respective peer
  void clearPeerBuff(unsigned int peer_id, unsigned long int loc);

  void resetChangeQueue(unsigned int peer_id);
  void resetRequests(unsigned int peer_id);

protected:
  std::vector<Peer>  peerList; // Peers that have been connected so far
  std::stack<Peer *> newPeers; // Peers added for first time

  int getPeer(unsigned int peer_id) const;
};
