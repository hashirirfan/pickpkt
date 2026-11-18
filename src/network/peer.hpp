#pragma once

#include "../core/File.h"
#include "sock.hpp"

#include <string>
#include <vector>

// For temp peer info handling
struct PeerInfo {
  unsigned int id;
  std::string  name;
  std::string  address;
};

class Peer {
public:
  Peer(unsigned int id, std::string source, int fd, std::string addr);

  unsigned int getID() const;
  std::string  getName() const;
  std::string  getAddress() const;
  std::string &getBuff();
  void         updateBuff(); // Append the incoming data to buff
  void         clearBuff(unsigned long int loc);

  void        sendMsg(std::string msg);
  std::string recvMsg();

private:
  unsigned int peer_id;
  std::string  name;
  std::string  address;
  std::string  buff; // Buffer that stores the incoming data before processing
  std::vector<Change> incomingChangeQueue;
  Socket              sock;
};

// The base class for NetworkManager
class PeerManager {
public:
  void newPeer(unsigned int id, std::string source, int fd, std::string addr);

  bool isEmpty() const;
  void display();

  void removeClosed();

  bool alreadyConnected(std::string ip);
  bool alreadyConnected(unsigned int id);

  int                       getPeerCount() const;
  std::vector<unsigned int> getPeerIDs() const;

  bool sendMessage(unsigned int peer_id, std::string msg);
  void recvMessage(unsigned int peer_id); // Updates the buff of respective peer
  std::string getPeerBuff(unsigned int peer_id);
  void        clearPeerBuff(unsigned int peer_id, unsigned long int loc);

protected:
  std::vector<Peer> peerList;

  int getPeer(unsigned int peer_id);
};
