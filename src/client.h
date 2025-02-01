#ifndef CLIENT_H
#define CLIENT_H

#include "lib/common.h"

struct ClientArgs
{
  char username[USERNAME_SIZE + 1];
  char server_ip[IP_SIZE + 1];
  short server_port;
};

#endif