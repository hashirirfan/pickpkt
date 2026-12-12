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
  Socket(int fd, int type, int event);

  int  getfd() const;
  bool checkEvent(int event = -1);
  void close();

  void enableReUse() const;
  void bindSock(std::string port);

protected:
  int    fd;
  int    type;
  int    event;
  pollfd sockPoll;
};

class StreamSocket : public Socket {
public:
  StreamSocket();
  // Special contrustor for already connected tcp sockets
  StreamSocket(int fd);

  void enableListening(int log);

  bool              connectTo(std::string ip);
  unsigned long int sendData(const void *data, unsigned int bytes);
  std::string       recvData();

  void replace(int fd); // Close the old fd and use provided fd
};

class DGramSocket : public Socket {
public:
  DGramSocket();
  DGramSocket(int event);

  void enableBroadcast() const;

  int broadcastMsg(std::string message);
};
