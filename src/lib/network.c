#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>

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