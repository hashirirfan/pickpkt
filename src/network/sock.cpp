#include "sock.hpp"

#include <iostream>
#include <netdb.h>
#include <poll.h>
#include <stdexcept>
#include <string.h>
#include <unistd.h>

#define RECV_BUFF_SIZE 5242880 // 5MiB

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

Socket::Socket(int fd, int type, int event) : fd{fd}, type{type}, event{event} {
  sockPoll.fd     = fd;
  sockPoll.events = event;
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

  freeaddrinfo(results);
}

void Socket::enableReUse() const {
  int yes = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
}

int Socket::getfd() const { return fd; }

// StreamSocket
StreamSocket::StreamSocket() : Socket{SOCK_STREAM, POLLIN} {}

StreamSocket::StreamSocket(int sockfd) : Socket{sockfd, SOCK_STREAM, POLLIN} {
  sockPoll.fd     = fd;
  sockPoll.events = event;
}

void StreamSocket::replace(int newFd) {
  close();
  fd          = newFd;
  sockPoll.fd = newFd;
}

void StreamSocket::enableListening(int log) { listen(fd, log); }

bool StreamSocket::connectTo(std::string ip) {
  addrinfo *info = setUpAddrInfo(ip.c_str(), "7040", SOCK_STREAM);

  std::cout << fd << "\n";
  return connect(fd, info->ai_addr, info->ai_addrlen) != -1;
}

unsigned long int StreamSocket::sendData(const void *data, unsigned int bytes) {
  return send(fd, data, bytes, MSG_NOSIGNAL);
}

std::string StreamSocket::recvData() {
  std::string data{};

  if (checkEvent()) {
    char buffer[RECV_BUFF_SIZE]{0};
    int  bytes = recv(fd, buffer, sizeof buffer, 0);

    if (bytes > 0) {
      data.assign(buffer, bytes);
    }
  }

  return data;
}

// DGramSocket
DGramSocket::DGramSocket() : Socket{SOCK_DGRAM, POLLIN} {};
DGramSocket::DGramSocket(int event) : Socket{SOCK_DGRAM, event} {};

void DGramSocket::enableBroadcast() const {
  int broadcast_flag = 1;
  setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &broadcast_flag,
             sizeof broadcast_flag);
}

int DGramSocket::broadcastMsg(std::string message) {
  addrinfo *bAddrInfo{};
  bAddrInfo = setUpAddrInfo("255.255.255.255", "7050", SOCK_DGRAM);

  int ret = sendto(fd, message.c_str(), message.size(), 0, bAddrInfo->ai_addr,
                   bAddrInfo->ai_addrlen);

  freeaddrinfo(bAddrInfo);

  return ret;
}
