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

  bool checkEvent(int event = -1);

  void enableListening(int log);
  void enableBroadcast() const;
  void enableReUse() const;

  void bindSock(std::string port);
  int  broadcastMsg(std::string message);
  bool connectTo(std::string ip);

  bool isConnected();
  int  getfd() const;

private:
  int    fd;
  int    type;
  int    event;
  pollfd sockPoll;
};
