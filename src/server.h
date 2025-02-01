#ifndef SERVER_H
#define SERVER_H

#include <argp.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "lib/network.h"
#include "lib/common.h"

#define DEFAULT_SERVER_BACKLOG 16

struct ServerArgs
{
  short port;
};

enum ClientState
{
  CLIENT_INIT = 0,
  CLIENT_MATCHMAKING,
  CLIENT_GAME
};

struct ClientInfo
{
  char ip[IP_SIZE + 1];
  short port;
  int fd;
  char username[USERNAME_SIZE + 1];
  enum ClientState state;
};

#endif