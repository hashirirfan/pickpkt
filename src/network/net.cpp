#include "net.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <sys/random.h>
#include <vector>

static unsigned int genNodeID() {
  unsigned int num;
  getrandom(&num, sizeof num, 0);

  return num % 1000000;
}

NetworkManger::NetworkManger(std::string name) : node_id{}, node_name{name} {
  try {
    std::string id = file_helpers::readRaw(root_dir / ".pickpkt" / "node");
    node_id        = stoul(id);

  } catch (std::runtime_error &err) { // Not stored before
    std::stringstream stream;
    node_id = genNodeID();
    stream << node_id;

    file_helpers::writeAtomic(root_dir / ".pickpkt" / "node", stream.str());
  }

  broadcastSock.enableBroadcast();
  std::cout << ":: Node ID: " << node_id << "\n";
}

void NetworkManger::handleNetwork() {
  announcePresence();

  std::unordered_map<unsigned int, PeerInfo> ips =
  peerLocator.findOthers(node_id);

  for (const auto &[peer_id, info] : ips) {
    if (node_id < peer_id &&
        !alreadyConnected(
        info.address)) { // The less condition prevents duplication
      std::cout << "Trying to connect with: " << info.address << "\n";
      if (!tcpMan.sendRequest(info, *this))
        std::cout << "Connection failed: " << info.address << "\n";
    }
  }

  if (std::chrono::steady_clock::now() - lastPing >= std::chrono::seconds(1))
    sendPings();

  for (Peer &p : peerList) {
    p.checkStatus();
    p.updateBuff();
  }

  tcpMan.acceptCon(*this, peerLocator, node_id);
}

std::string NetworkManger::encodeChange(const Change &c) {
  std::ostringstream stream(std::ios::binary);

  long unsigned int nameBytes{c.file_name.size()};
  long unsigned int dataBytes{c.payload_bytes.size()};
  // totalBytes excluding the header, hash and kind which make about 21 bytes
  long unsigned int totalBytes{nameBytes + dataBytes + 5};

  // Writing header in the stream
  // Only writing data size and total size as the other can be calculated on
  // runtime
  stream.write(reinterpret_cast<const char *>(&totalBytes), 8);
  stream.write(reinterpret_cast<const char *>(&dataBytes), 8);

  const auto kind = static_cast<std::underlying_type_t<ChangeKind>>(c.kind);
  stream.write(reinterpret_cast<const char *>(&kind), 1);
  stream.write(reinterpret_cast<const char *>(&c.hash), 4);
  stream.write(c.file_name.data(), c.file_name.size());
  stream.write(c.payload_bytes.data(), c.payload_bytes.size());

  const auto peerList = getPeerIDs();

  return stream.str();
}

// Will send changes to every peer; if explicitly no peer_id is given
void NetworkManger::sendChanges(const std::vector<Change> &queue,
                                unsigned int               peer_id) {
  for (const Change &c : queue) {
    const auto  peerList = getPeerIDs();
    std::string finalData{encodeChange(c)};

    if (peer_id) { // Explicit peer_id was given
      std::cout << "Sending Change of " << c.file_name << "only to: " << peer_id
                << "\n";
      sendMessage(peer_id, finalData);
    } else // Send the Change to every connected peer
      for (unsigned int pid : peerList) {
        std::cout << "Sending Change of " << c.file_name << " to: " << pid
                  << "\n";
        sendMessage(pid, finalData);
      }
  }
}

void NetworkManger::sendRequests(const std::vector<std::string> &files,
                                 unsigned int                    peer_id) {
  for (const std::string &name : files) {

    std::ostringstream stream(std::ios::binary);

    long unsigned int nameBytes{name.size()};
    // totalBytes is set to 0, so to differ from "Change"
    long unsigned int dataBytes{nameBytes}; // Sign of MISMATCH req
    long unsigned int totalBytes{0};

    // Header
    stream.write(reinterpret_cast<const char *>(&totalBytes), 8);
    stream.write(reinterpret_cast<const char *>(&dataBytes), 8);

    // name of requested file
    stream.write(name.data(), name.size());

    std::string finalData{stream.str()};

    // This request must go only to the peer whose file hash was not
    // matched
    sendMessage(peer_id, finalData);
  }
}

void NetworkManger::sendPings() {

  std::ostringstream stream(std::ios::binary);

  // Header is made all zeros
  long unsigned int dataBytes{0};
  long unsigned int totalBytes{0};

  // Header
  stream.write(reinterpret_cast<const char *>(&totalBytes), 8);
  stream.write(reinterpret_cast<const char *>(&dataBytes), 8);

  std::string finalData{stream.str()};

  for (Peer &p : peerList) {
    p.sendMsg(finalData);
  }

  // Update the time of last ping
  lastPing = std::chrono::steady_clock::now();
}

void NetworkManger::sendAllToNew(const std::vector<Change> &queue) {
  while (!newPeers.empty()) {
    for (const Change &c : queue)
      newPeers.top()->sendMsg(encodeChange(c));

    newPeers.pop();
  }
}

bool NetworkManger::anyNewPeer() const { return !newPeers.empty(); }

std::vector<Change> NetworkManger::getChanges(unsigned int peer_id) {
  int index = getPeer(peer_id);

  if (index == -1)
    return {};

  peerList[index].parseBuff();

  std::vector<Change> temp = peerList[index].getChangeQueue();
  peerList[index].resetChangeQueue(); // i.e taking Change out the queue
  return temp;
}

std::vector<std::string> NetworkManger::getRequests(unsigned int peer_id) {
  int index = getPeer(peer_id);

  if (index == -1)
    return {};

  peerList[index].parseBuff();
  std::vector<std::string> temp = peerList[index].getRequests();
  peerList[index].resetRequests(); // i.e taking Requests out the queue

  return temp;
}

void NetworkManger::announcePresence() {
  std::ostringstream msg;
  // Using '/' as delimiter
  msg << "/" << std::setw(6) << std::setfill('0') << node_id << "," << node_name
      << "/";
  broadcastSock.broadcastMsg(msg.str());
}
