#pragma once

#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <string>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <poll.h>

class Socket {
public:
  Socket(int type, int event);

  // Special contrustor for already connected tcp sockets
  Socket(int sockfd);

  bool checkEvent(int event = -1);

  void enableListening(int log);
  void enableBroadcast() const;
  void enableReUse() const;

  void bindSock(std::string port);
  int  broadcastMsg(std::string message);
  bool connectTo(std::string ip);

  void replace(int fd); // Close the old fd and use provided fd
  void close();

  bool isConnected();
  int  getfd() const;

  unsigned long int sendData(const void *data, unsigned int bytes);
  std::string       recvData();

private:
  int    fd;
  int    type;
  int    event;
  pollfd sockPoll;
};
