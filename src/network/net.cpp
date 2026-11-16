#include "net.hpp"

#include <cstring>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <sys/random.h>
#include <type_traits>
#include <vector>

#include <string.h>

static unsigned int genNodeID() {
  unsigned int num;
  getrandom(&num, sizeof num, 0);

  return num % 1000000;
}

NetworkManger::NetworkManger(std::string name)
    : node_id{genNodeID()}, node_name{name} {
  std::cout << "Node -> " << node_id << "\n";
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

#ifdef PEER_MAP
  std::cout << "Outside Peer Map : ";
  std::cout << ips.size() << "\n";
  for (const auto &[peer_id, peer] : ips) {
    std::cout << "name: " << peer.name << " id: " << peer.id
              << " addr: " << peer.address << "\n";
  }
#endif

  tcpMan.acceptCon(*this, ips);
}

void NetworkManger::sendChanges(const std::vector<Change> &queue) {
  for (const Change &c : queue) {
    std::cout << "FileName: " << c.file_name << "\n";
    std::cout << "Hash: " << c.hash << "\n";
    std::cout << "Data: " << c.payload_bytes << "\n";

    std::ostringstream stream(std::ios::binary);

    long unsigned int nameBytes{c.file_name.size()};
    long unsigned int dataBytes{c.payload_bytes.size()};
    long unsigned int totalBytes{nameBytes + dataBytes};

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

    std::string finalData{stream.str()};

    // Send the Change to every connected peer
    for (unsigned int peer_id : peerList) {
      sendMessage(peer_id, finalData);
    }
  }
}

// BUG: In case of partial data, we are not retaining the partial data unless we
// receive the other part
// TODO: So, we have to create a separate dataBuff for each peer
std::vector<Change> NetworkManger::recvChanges(unsigned int peer_id) {
  std::vector<Change> queue{};
  std::string         rawData{recvMessage(peer_id)};
  unsigned long int   offset{};

  while (offset < rawData.size()) {
    Change            c;
    unsigned long int totalBytes{};
    unsigned long int dataBytes{};

    if (rawData.size() < 16 + offset) // Incomplete header
      return queue;

    // Extract the header information
    memcpy(&totalBytes, rawData.data() + offset, 8);
    offset += 8;

    memcpy(&dataBytes, rawData.data() + offset, 8);
    offset += 8;

    if (rawData.size() < 16 + totalBytes) // Data part is incomplete
      return queue;

    memcpy(&c.kind, rawData.data() + offset, 1);
    offset += 1;

    memcpy(&c.hash, rawData.data() + offset, 4);
    offset += 4;

    c.file_name.assign(rawData.data() + offset, totalBytes - dataBytes);
    offset += (totalBytes - dataBytes);
    c.payload_bytes.assign(rawData.data() + offset, dataBytes);
    offset += dataBytes;

    queue.push_back(c);
  }

  return queue;
}

void NetworkManger::announcePresence() {
  Socket broadcastSock{SOCK_DGRAM, POLLOUT};
  broadcastSock.enableBroadcast();

  std::ostringstream msg;
  // Using '/' as delimiter
  msg << "/" << std::setw(6) << std::setfill('0') << node_id << "," << node_name
      << "/";

  broadcastSock.broadcastMsg(msg.str());
}
