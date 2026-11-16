#include "connmgr.hpp"

#include <iostream>

ConnectionManager::ConnectionManager(std::string port)
    : sock{SOCK_STREAM, POLLIN} {
  sock.bindSock(port);
  sock.enableListening(20);
}

bool ConnectionManager::acceptCon(
PeerManager &mgr, std::unordered_map<unsigned int, PeerInfo> idMap) {
  if (sock.checkEvent()) {
    sockaddr_storage reqAddr;
    unsigned int     size = sizeof reqAddr;

    std::cout << "Accepting an incoming request !!\n";

    int newfd = accept(sock.getfd(), (sockaddr *)&reqAddr, &size);

    if (newfd == -1) {
      printf("Error: failed to accept connection !!\n");
      throw std::invalid_argument{"connection failed !!"};
    }

    char ipAddr[24];
    inet_ntop(AF_INET, &((sockaddr_in *)&reqAddr)->sin_addr, ipAddr,
              sizeof ipAddr - 1);

    PeerInfo peer;

    // Finding the requesting peer's info in our map created by UDP Listener
    for (const auto &[id, info] : idMap) {
      if (info.address == ipAddr) {
        peer = info;
        break;
      }
    }

    mgr.newPeer(peer.id, peer.name, newfd, ipAddr);
    return true;
  }

  return false;
}

bool ConnectionManager::sendRequest(PeerInfo peer, PeerManager &mgr) {
  Socket peerSock{SOCK_STREAM, POLLIN};
  if (peerSock.connectTo(peer.address)) {
    mgr.newPeer(peer.id, peer.name, peerSock.getfd(), peer.address);
    return true;
  } else
    return false;
}
