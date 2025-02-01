#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>

#include "network.h"

int connect_client(char *ip, short port)
{
  int connect_fd;

  if ((connect_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
  {
    perror("Socket");
    return -1;
  }

  struct sockaddr_in server_addr;

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0)
  {
    fprintf(stderr, "Error while parsing IP addresss");
    return -1;
  }

  if (connect(connect_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("Connect");
    return -1;
  }

  return connect_fd;
}

int setup_server(short port, int backlog)
{
  int listen_fd;

  struct sockaddr_in server_addr;

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(port);

  if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
  {
    perror("Socket");
    return -1;
  }

  if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("Bind");
    shutdown(listen_fd, SHUT_RDWR);
    return -1;
  }

  if (listen(listen_fd, backlog) < 0)
  {
    perror("Listen");
    shutdown(listen_fd, SHUT_RDWR);
    return -1;
  }

  return listen_fd;
}

int accept_connection(int listen_fd, char *client_ip, short *port)
{
  int accepted_fd;

  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  memset(&client_addr, 0, client_addr_len);
  if ((accepted_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_addr_len)) < 0)
  {
    perror("Accept");
    shutdown(listen_fd, SHUT_RDWR);
    return -1;
  }

  inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
  *port = ntohs(client_addr.sin_port);

  return accepted_fd;
}

void init_poll(struct PollHandler *handler, int listen_fd)
{
  handler->fds[0].fd = listen_fd;
  handler->fds[0].events = POLLIN;

  for (int idx = 1; idx < MAX_POLL_SIZE; idx++)
  {
    handler->fds[idx].fd = -1;
    handler->fds[idx].events = 0;
  }

  handler->allocated = 1;
  handler->current = 1;
}

int find_open_poll(struct PollHandler *handler)
{
  int idx = 1;
  for (; idx < handler->allocated; idx++)
  {
    if (handler->fds[idx].fd == -1)
    {
      return idx;
    }
  }

  if (handler->allocated == MAX_POLL_SIZE)
  {
    fprintf(stderr, "Reached max poll size, unable to allocate fd to poll");
    return -1;
  }

  idx = handler->allocated;
  handler->allocated++;
  return idx;
}

void set_poll_at(struct PollHandler *handler, int idx, int accepted_fd)
{
  handler->fds[idx].fd = accepted_fd;
  handler->fds[idx].events = POLLIN;
}
