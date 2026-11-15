#include "finder.hpp"

#include <sstream>

Finder::Finder(std::string port) : sock{SOCK_DGRAM, POLLIN} {
  sock.enableReUse();
  sock.bindSock(port.c_str());
}

std::unordered_map<unsigned int, std::string>
Finder::findOthers(unsigned int myID) {
  std::unordered_map<unsigned int, std::string> vec;

  while (sock.checkEvent()) {

    // std::cout << "Started Finding !!\n";
    sockaddr_storage senderAddr;
    unsigned int     size = sizeof(senderAddr);
    char             buffer[128];

    int bytes = recvfrom(sock.getfd(), buffer, sizeof buffer, 0,
                         (sockaddr *)&senderAddr, &size);

    std::stringstream stream{buffer};

    if (bytes)
      for (std::string token; std::getline(stream, token, '/');) {
        if (token.size() <= 1 || !std::isdigit(token.at(1)))
          continue;

        unsigned int peer_id = stoul(token);
        if (peer_id != myID) {
          char buff[24]{};
          inet_ntop(senderAddr.ss_family,
                    &((sockaddr_in *)&senderAddr)->sin_addr, buff,
                    sizeof buff - 1);
          vec.insert({peer_id, buff});
        }
      }
  }

  return vec;
}
