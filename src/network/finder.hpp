#pragma once

#include "./sock.hpp"
#include <unordered_map>

// UDP listener to locate peers on network
class Finder {
public:
  Finder(std::string port);
  std::unordered_map<unsigned int, std::string> findOthers(unsigned int myID);

private:
  Socket sock;
};
