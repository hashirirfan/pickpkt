#include "peer.hpp"

#include <iostream>
#include <string>
#include <vector>

Peer::Peer(unsigned int id, std::string source, int fd, std::string addr)
    : peer_id{id}, name{source}, address{addr}, sock{fd} {};

unsigned int Peer::getID() const { return peer_id; }
std::string  Peer::getName() const { return name; }
std::string  Peer::getAddress() const { return address; }

void Peer::sendMsg(std::string msg) {
  std::cout << sock.sendData(msg.data(), msg.size()) << "\n";
}
std::string Peer::recvMsg() { return sock.recvData(); }

void PeerManager::newPeer(unsigned int id, std::string source, int fd,
                          std::string addr) {
  peerList.push_back(Peer{id, source, fd, addr});
}

bool PeerManager::isEmpty() const { return peerList.size() == 0; }

void PeerManager::display() {
  std::cout << "__________________Connected_________________________\n";
  for (Peer &p : peerList) {
    std::cout << p.getID() << " |" << p.getAddress() << " : " << p.getName()
              << " |\n";
  }

  std::cout << "____________________________________________________\n";
}

void PeerManager::removeClosed() {}

bool PeerManager::alreadyConnected(std::string ip) {
  for (const Peer &p : peerList) {
    if (p.getAddress() == ip)
      return true;
  }

  return false;
}
bool PeerManager::alreadyConnected(unsigned int id) {
  for (const Peer &p : peerList) {
    if (p.getID() == id)
      return true;
  }

  return false;
}

int PeerManager::getPeerCount() const { return peerList.size(); }

std::vector<unsigned int> PeerManager::getPeerIDs() const {
  std::vector<unsigned int> list;

  for (const Peer &p : peerList) {
    list.push_back(p.getID());
  }

  return list;
}

bool PeerManager::sendMessage(unsigned int peer_id, std::string msg) {
  for (Peer &p : peerList) {
    if (p.getID() == peer_id) {
      p.sendMsg(msg);
      return true;
    }
  }
  return false;
}

std::string PeerManager::recvMessage(unsigned int peer_id) {
  for (Peer &p : peerList) {
    if (p.getID() == peer_id) {
      return p.recvMsg();
    }
  }

  return {};
}
