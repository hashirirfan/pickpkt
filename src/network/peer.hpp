#pragma once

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

  void        sendMsg(std::string msg);
  std::string recvMsg();

private:
  unsigned int peer_id;
  std::string  name;
  std::string  address;
  Socket       sock;
};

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

  bool        sendMessage(unsigned int peer_id, std::string msg);
  std::string recvMessage(unsigned int peer_id);

private:
  std::vector<Peer> peerList;
};
