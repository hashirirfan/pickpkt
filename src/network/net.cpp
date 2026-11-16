#include "net.hpp"

#include <iomanip>
#include <iostream>
#include <sys/random.h>

static unsigned int genNodeID() {
  unsigned int num;
  getrandom(&num, sizeof num, 0);

  return num % 1000000;
}

NetworkManger::NetworkManger(std::string name)
    : node_id{genNodeID()}, node_name{name} {}

void NetworkManger::handleNetwork() {
  announcePresence();

  std::unordered_map<unsigned int, PeerInfo> ips =
  peerLocator.findOthers(node_id);

  for (const auto &[peer_id, info] : ips) {
    if (node_id < peer_id &&
        !peers.alreadyConnected(
        info.address)) { // The less condition prevents duplication
      std::cout << "Trying to connect with: " << info.address << "\n";
      if (!tcpMan.sendRequest(info, peers))
        std::cout << "Connection failed: " << info.address << "\n";
    }
  }

  tcpMan.acceptCon(peers, ips);
  peers.display();
}

int NetworkManger::getPeerCount() const { return peers.getCount(); }

bool NetworkManger::send(unsigned int peer, std::string msg) {
  return peers.sendMessage(peer, msg);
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
