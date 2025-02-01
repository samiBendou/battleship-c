#ifndef SERVER_H
#define SERVER_H

#include <argp.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "lib/network.h"
#include "lib/common.h"
#include "lib/game.h"

#define DEFAULT_SERVER_BACKLOG 16

struct ServerArgs
{
  short port;
};

enum ClientStateType
{
  CLIENT_INIT = 0,
  CLIENT_MATCHMAKING,
  CLIENT_GAME
};

union ClientStateData
{
  void *init;
  void *matchmaking;
  struct GameState game;
};

struct ClientState
{
  enum ClientStateType type;
  union ClientStateData data;
};

struct ClientInfo
{
  char ip[IP_SIZE + 1];
  short port;
  int fd;
  char username[USERNAME_SIZE + 1];
  struct ClientState state;
};

#endif