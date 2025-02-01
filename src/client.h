#ifndef CLIENT_H
#define CLIENT_H

#define USERNAME_SIZE 32
#define IP_SIZE 15

struct ClientArgs
{
  char username[USERNAME_SIZE + 1];
  char server_ip[IP_SIZE + 1];
  short server_port;
};

enum ClientStateType
{
  CLIENT_MATCHMAKING,
  CLIENT_GAME
};

#endif