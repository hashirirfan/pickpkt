#include "finder.hpp"
#include "peer.hpp"

#include <iostream>
#include <sstream>

Finder::Finder(std::string port) : sock{SOCK_DGRAM, POLLIN} {
  sock.enableReUse();
  sock.bindSock(port.c_str());
}

std::unordered_map<unsigned int, PeerInfo>
Finder::findOthers(unsigned int myID) {
  std::unordered_map<unsigned int, PeerInfo> vec;

  while (sock.checkEvent()) {

    sockaddr_storage senderAddr;
    unsigned int     size = sizeof(senderAddr);
    char             buffer[128];

    int bytes = recvfrom(sock.getfd(), buffer, sizeof buffer, 0,
                         (sockaddr *)&senderAddr, &size);

    std::stringstream stream{buffer};
    std::cout << "Received announcement: " << stream.str() << "\n";

    if (bytes)
      for (std::string token; std::getline(stream, token, '/');) {
        if (token.size() <= 1 || !std::isdigit(token.at(0)))
          continue;

        PeerInfo info{extractInfo(token, senderAddr)};

        if (info.id != myID)
          vec.insert({info.id, info});
      }
  }

  return vec;
}

// Helper func, to be only called for valid token containing "node_id,name"
PeerInfo Finder::extractInfo(std::string token, sockaddr_storage addr) {
  std::stringstream tok{token};
  PeerInfo          info;

  for (std::string part; std::getline(tok, part, ',');) {
    if (std::isdigit(part.at(0)) &&
        part.length() == 6) // Our peer_id is only 6 digits
    {
      info.id = std::stoul(part);
    } else { // When both conditions fail it must be name
      info.name = part;
    }
  }

  char buff[24]{};
  inet_ntop(addr.ss_family, &((sockaddr_in *)&addr)->sin_addr, buff,
            sizeof buff - 1);

  info.address = buff;

  return info;
}
