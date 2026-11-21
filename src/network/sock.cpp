#include "sock.hpp"

#include <poll.h>
#include <stdexcept>
#include <string.h>
#include <unistd.h>

static addrinfo *setUpAddrInfo(const char *ip, const char *port, int sockType) {
  addrinfo *results{nullptr};
  addrinfo  hints{};
  hints.ai_family   = AF_INET;
  hints.ai_socktype = sockType;
  hints.ai_flags    = AI_PASSIVE;

  if (getaddrinfo(ip, port, &hints, &results) == -1) {
    printf("Error: failed to setup addrinfo !!\n");
    throw std::runtime_error{"failed to setup address structures !!"};
  }

  return results;
}

Socket::Socket(int type, int event)
    : fd{socket(AF_INET, type, 0)}, type{type}, event{event}, sockPoll{} {
  sockPoll.fd     = fd;
  sockPoll.events = event;
}

Socket::Socket(int sockfd)
    : fd{sockfd}, type{SOCK_STREAM}, event{POLLIN}, sockPoll{} {
  sockPoll.fd     = fd;
  sockPoll.events = event;
}

void Socket::replace(int newFd) {
  close();
  fd          = newFd;
  sockPoll.fd = newFd;
}

void Socket::close() { ::close(fd); }

bool Socket::checkEvent(int event) {
  if (event == -1)
    event = this->event;

  if (poll(&sockPoll, 1, 30))
    if (sockPoll.revents & event) {
      return true;
    }

  return false;
}

void Socket::bindSock(std::string port) {
  addrinfo *results;
  results = setUpAddrInfo(NULL, port.c_str(), type);

  int yes = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  if (bind(fd, results->ai_addr, results->ai_addrlen) == -1) {
    printf("Error: failed to bind socket !!\n");
    throw std::invalid_argument{"socket binding failed !!"};
  };
}

void Socket::enableListening(int log) { listen(fd, log); }

void Socket::enableBroadcast() const {
  int broadcast_flag = 1;
  setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &broadcast_flag,
             sizeof broadcast_flag);
}

void Socket::enableReUse() const {
  int yes = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
}

int Socket::broadcastMsg(std::string message) {
  addrinfo *bAddrInfo{};
  bAddrInfo = setUpAddrInfo("255.255.255.255", "7050", SOCK_DGRAM);

  return sendto(fd, message.c_str(), message.size(), 0, bAddrInfo->ai_addr,
                bAddrInfo->ai_addrlen);
}

int Socket::getfd() const { return fd; }

bool Socket::connectTo(std::string ip) {
  addrinfo *info = setUpAddrInfo(ip.c_str(), "7040", SOCK_STREAM);

  return connect(fd, info->ai_addr, info->ai_addrlen) != -1;
}

bool Socket::isConnected() {
  char buff[24];

  if (checkEvent(POLLIN)) {
    int bytes = recv(fd, buff, sizeof buff, 0);

    if (!bytes) {
      ::close(fd);
      return false;
    }
  }

  return true;
}

unsigned long int Socket::sendData(const void *data, unsigned int bytes) {
  return send(fd, data, bytes, MSG_NOSIGNAL);
}

std::string Socket::recvData() {
  std::string data{};

  if (checkEvent()) {
    char buffer[512]{0};
    int  bytes = recv(fd, buffer, sizeof buffer, 0);

    if (bytes > 0) {
      data.assign(buffer, bytes);
    }
  }

  return data;
}
