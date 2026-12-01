#include "peer.hpp"

#include <chrono>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

Peer::Peer(unsigned int id, std::string source, int fd, std::string addr)
    : peer_id{id}, name{source}, address{addr}, sock{fd} {};

unsigned int Peer::getID() const { return peer_id; }
std::string  Peer::getName() const { return name; }
std::string  Peer::getAddress() const { return address; }

std::vector<Change> Peer::getChangeQueue() const { return incomingChangeQueue; }
std::vector<std::string> Peer::getRequests() const { return incomingRequests; }

void Peer::resetChangeQueue() { incomingChangeQueue.clear(); }

void Peer::resetRequests() { incomingRequests.clear(); }

void Peer::updateBuff() {
  std::string data;
  data = recvMsg();
  buff.append(data);
}

void Peer::clearBuff(unsigned long int loc) { buff.erase(0, loc); };

void Peer::extractChange(Change &c, std::string &tempBuff,
                         unsigned long int &offset,
                         unsigned long int  totalBytes,
                         unsigned long      dataBytes) {
  memcpy(&c.kind, tempBuff.data() + offset, 1);
  offset += 1;

  memcpy(&c.hash, tempBuff.data() + offset, 4);
  offset += 4;

  // 5 -> Size of hash and kind
  c.file_name.assign(tempBuff.data() + offset, totalBytes - dataBytes - 5);
  offset += (totalBytes - dataBytes - 5);
  c.payload_bytes.assign(tempBuff.data() + offset, dataBytes);
  offset += dataBytes;
}

void Peer::extractReq(std::string &name, std::string &tempBuff,
                      unsigned long int &offset, unsigned long int nameBytes) {

  name.assign(tempBuff.data() + offset, nameBytes);
  offset += (nameBytes);
}

void Peer::parseBuff() {

  std::string       tempBuff{buff};
  unsigned long int offset{};
  unsigned long int prevOff{};

  while (offset < tempBuff.size()) {
    // totalBytes excluding the header, hash and kind which make about 21 bytes
    unsigned long int totalBytes{};
    unsigned long int dataBytes{};

    if (tempBuff.size() < 16 + offset) // Incomplete header
      return;

    // Extract the header information
    memcpy(&totalBytes, tempBuff.data() + offset, 8);
    offset += 8;

    memcpy(&dataBytes, tempBuff.data() + offset, 8);
    offset += 8;

    if (totalBytes) {                            // Change struct parsing
      if (tempBuff.size() - offset < totalBytes) // Data part is incomplete
        return;
      Change c;
      extractChange(c, tempBuff, offset, totalBytes, dataBytes);
      incomingChangeQueue.push_back(c);
      std::cout << "Parsed incoming Change:" << std::boolalpha
                << (c.kind == ChangeKind::PATCH) << " for file: " << c.file_name
                << "\n";

    } else if (!dataBytes) { // Both are zero i.e ping
      // Update last ping time
      lastPing = std::chrono::steady_clock::now();

    } else { // MISMATCH request

      if (tempBuff.size() - offset < dataBytes) // Data part is incomplete
        return;

      std::string name;
      extractReq(name, tempBuff, offset, dataBytes);
      incomingRequests.push_back(name);

      std::cout << "Parsed incoming req for file: " << name << "\n";
    }

    // Remove the parsed change from the buff
    clearBuff(offset - prevOff);

    prevOff = offset;
  }
}

void Peer::checkStatus() {
  if (std::chrono::steady_clock::now() - lastPing >= std::chrono::seconds(10))
    status = PeerStatus::STALE;
  else
    status = PeerStatus::ACTIVE;
}

void Peer::reActivate(int newfd) {
  status   = PeerStatus::ACTIVE;
  lastPing = std::chrono::steady_clock::now();
  sock.replace(newfd);
  buff.clear();
}

bool Peer::isActive() const { return status == PeerStatus::ACTIVE; }

void Peer::sendMsg(std::string msg) { sock.sendData(msg.data(), msg.size()); }

std::string Peer::recvMsg() { return sock.recvData(); }

void PeerManager::newPeer(unsigned int id, std::string source, int fd,
                          std::string addr) {

  int index = getPeer(id);
  if (index == -1) // First connection
  {
    std::cout << "Added new Peer: " << id << " at " << addr << "\n";
    peerList.push_back(Peer{id, source, fd, addr});

    // Stacking up the new peers, to send them prev data one by one
    newPeers.push(&peerList.at(peerList.size() - 1));
  } else // Reconnecting
  {
    std::cout << "Reconnected with: " << id << " at " << addr << "\n";
    peerList[index].reActivate(fd);
  }
}

bool PeerManager::isEmpty() const { return peerList.size() == 0; }

void PeerManager::display() {
  std::cout << "__________________Connected_________________________\n";
  for (Peer &p : peerList) {
    std::cout << "| " << p.getID() << " | " << p.getName() << " at "
              << p.getAddress() << " | ";

    if (p.isActive())
      std::cout << "Active";
    else
      std::cout << "Stale";

    std::cout << " |\n";
  }

  std::cout << "____________________________________________________\n";
}

bool PeerManager::alreadyConnected(std::string ip) {
  for (const Peer &p : peerList) {
    if (p.getAddress() == ip && p.isActive())
      return true;
  }

  return false;
}
bool PeerManager::alreadyConnected(unsigned int id) {
  for (const Peer &p : peerList) {
    if (p.getID() == id && p.isActive())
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

std::vector<PeerInfo> PeerManager::getPeers() const {
  std::vector<PeerInfo> peers;

  for (const Peer &p : peerList) {
    peers.push_back({p.getID(), p.getName(), p.getAddress(), p.isActive()});
  }

  return peers;
}

int PeerManager::getPeer(unsigned int peer_id) const {
  for (unsigned int i = 0; i < peerList.size(); i++) {
    if (peerList[i].getID() == peer_id)
      return i;
  }

  return -1;
}

bool PeerManager::sendMessage(unsigned int peer_id, std::string msg) {
  int index = getPeer(peer_id);

  if (index == -1)
    return false;

  peerList[index].sendMsg(msg);
  return true;
}

void PeerManager::recvMessage(unsigned int peer_id) {
  int index = getPeer(peer_id);

  if (index == -1)
    return;

  peerList[index].updateBuff();
}

void PeerManager::clearPeerBuff(unsigned int peer_id, unsigned long int loc) {
  int index = getPeer(peer_id);

  if (index == -1)
    return;

  peerList[index].clearBuff(loc);
}

void PeerManager::resetChangeQueue(unsigned int peer_id) {
  int index = getPeer(peer_id);

  if (index == -1)
    return;

  peerList[index].resetChangeQueue();
}

void PeerManager::resetRequests(unsigned int peer_id) {
  int index = getPeer(peer_id);

  if (index == -1)
    return;

  peerList[index].resetRequests();
}
