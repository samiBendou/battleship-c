
#include "server.h"

const char *argp_program_version = "battleship-server 0.1";
const char *argp_program_bug_address = "sbdh75@gmail.com";

static char doc[] = "Online battleship game.";
static char args_doc[] = "";
static struct argp_option options[] = {
    {"port", 'p', NULL, 0, "Port of the server.", 0},
    {0}};

static error_t parse_opt(int key, char *_arg, struct argp_state *state)
{
  _arg = _arg;
  struct ServerArgs *args = state->input;
  char *value = state->argv[state->next];

  switch (key)
  {
  case 'p':
    args->port = atoi(value);
    return 0;
  case ARGP_KEY_ARG:
    return 0;
  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

int parse_args(int argc, char **argv, struct ServerArgs *args)
{
  args->port = DEFAULT_SERVER_PORT;

  static struct argp argp = {options, parse_opt, args_doc, doc, 0, 0, 0};

  if (argp_parse(&argp, argc, argv, 0, 0, args) != 0)
  {
    perror("Argparse");
    return -1;
  }

  return 0;
}

int handle_connection(struct ClientInfo *info)
{
  return 0;
}

int main(int argc, char **argv)
{
  struct ServerArgs args;

  if (parse_args(argc, argv, &args) < 0)
  {
    return EXIT_FAILURE;
  }

  int listen_fd = setup_server(args.port, DEFAULT_SERVER_BACKLOG);
  if (listen_fd < 0)
  {
    return EXIT_FAILURE;
  }

  printf("Server listening on port %d...\n", args.port);

  struct PollHandler handler = {0};
  struct ClientInfo infos[MAX_POLL_SIZE] = {0};

  init_poll(&handler, listen_fd);
  while (1)
  {
    if (poll(handler.fds, handler.allocated, -1))
    {
      perror("Poll");
      return EXIT_FAILURE;
    }

    handler.current = handler.allocated;
    for (int idx = 0; idx < handler.current; idx++)
    {
      if (!(handler.fds[idx].revents & POLLIN))
      {
        continue;
      }

      if (handler.fds[idx].fd != listen_fd)
      {

        if (handle_connection(&infos[idx]) <= 0)
        {
          handler.fds[idx].fd = -1;
        }
        continue;
      }

      int open_idx = find_open_poll(&handler);
      if (open_idx < 0)
      {
        continue;
      }
      int accepted_fd = accept_connection(listen_fd, infos[open_idx].ip, &infos[open_idx].port);
      set_poll_at(&handler, open_idx, accepted_fd);
    }
  }
}