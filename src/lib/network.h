#ifndef NETWORK_H
#define NETWORK_H

#include <poll.h>

#define DEFAULT_SERVER_PORT 8000
#define MAX_POLL_SIZE 256

struct PollHandler
{
  struct pollfd fds[MAX_POLL_SIZE];
  int allocated;
  int current;
};

int connect_client(char *ip, short port);
int setup_server(short port, int backlog);
int accept_connection(int listen_fd, char *client_ip, short *port);

void init_poll(struct PollHandler *handler, int listen_fd);
int find_open_poll(struct PollHandler *handler);
void set_poll_at(struct PollHandler *handler, int idx, int accepted_fd);

#endif