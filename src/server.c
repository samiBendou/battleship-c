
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

void reset_client_info(struct ClientInfo *info)
{
  memset(info, 0, sizeof(struct ClientInfo));
}

struct ServerArgs args;
struct PollHandler handler = {0};
struct ClientInfo infos[MAX_POLL_SIZE] = {0};

enum MatchmakingResult
{
  MATCHMAKING_OK = 0,
  MATCHMAKING_LAST_FAILED,
  MATCHMAKING_OPPONENT_FAILED,

};

enum MatchmakingResult try_matchmaking(const struct ClientInfo *last, const struct ClientInfo *other)
{
  if (write(other->fd, last->username, USERNAME_SIZE + 1) != USERNAME_SIZE + 1)
  {
    perror("Write");
    return MATCHMAKING_OPPONENT_FAILED;
  }

  char ack = 'a';
  int read_ack = read(other->fd, &ack, 1);
  if (read_ack < 0)
  {
    perror("Read");
    return MATCHMAKING_OPPONENT_FAILED;
  }

  if (read_ack == 0)
  {
    return MATCHMAKING_OPPONENT_FAILED;
  }

  if (write(last->fd, other->username, USERNAME_SIZE + 1) != USERNAME_SIZE + 1)
  {
    perror("Write");
    return MATCHMAKING_LAST_FAILED;
  }

  read_ack = read(last->fd, &ack, 1);
  if (read_ack < 0)
  {
    perror("Read");
    return MATCHMAKING_LAST_FAILED;
  }

  return MATCHMAKING_OK;
}

int find_opponent(const struct ClientInfo *info)
{
  for (int idx = 0; idx < MAX_POLL_SIZE; idx++)
  {
    if (&infos[idx] == info)
    {
      continue;
    }

    if (infos[idx].state.type != CLIENT_MATCHMAKING)
    {
      continue;
    }
    return idx;
  }

  return -1;
}

int handle_connection(struct ClientInfo *info)
{
  switch (info->state.type)
  {
  case CLIENT_INIT:
  {
    if (read(info->fd, info->username, USERNAME_SIZE + 1) <= 0)
    {
      perror("Read");
      return -1;
    }

    printf("Searching a match for %s at %s:%hu...\n", info->username, info->ip, info->port);

    info->state.type = CLIENT_MATCHMAKING;
    int opponent_idx = find_opponent(info);
    if (opponent_idx < 0)
    {
      return 0;
    }

    struct ClientInfo *opponent = &infos[opponent_idx];
    switch (try_matchmaking(info, opponent))
    {
    case MATCHMAKING_LAST_FAILED:
      return -1;
    case MATCHMAKING_OPPONENT_FAILED:
      return opponent_idx;
    case MATCHMAKING_OK:
      info->state.type = CLIENT_GAME;
      info->state.data.game.type = GAME_PLACING;
      info->state.data.game.data.placing.idx = -1;

      opponent->state.type = CLIENT_GAME;
      opponent->state.data.game.type = GAME_PLACING;
      opponent->state.data.game.data.placing.idx = -1;

      printf("Match found between %s and %s\n", info->username, opponent->username);
      return 0;
    }

    return 0;
  }

  case CLIENT_MATCHMAKING:
    return -1;
  case CLIENT_GAME:
  {
    struct GameState *game = &info->state.data.game;
    switch (info->state.data.game.type)
    {
    case GAME_PLACING:
    {
      struct GamePlacingData *placing = &game->data.placing;
      if (placing->idx == -1)
      {
        char ack;
        if (read(info->fd, &ack, 1) != 1)
        {
          perror("Read");
          return -1;
        }
        memcpy(&placing->boat, &all_boats[++placing->idx], sizeof(struct Boat));
        if (write(info->fd, placing, sizeof(struct GamePlacingData)) != sizeof(struct GamePlacingData))
        {
          perror("Write");
          return -1;
        }

        return 0;
      }

      if (placing->idx < COUNT_BOAT)
      {
        struct Boat *boat = &game->map.boats[placing->idx];
        if (read(info->fd, boat, sizeof(struct Boat)) != sizeof(struct Boat))
        {
          perror("Read");
          return -1;
        }

        fprintf(stdout, "%s> %d:%d, %d, %d\n", info->username, boat->x, boat->y, boat->length, placing->idx);
        if (has_valid_position(game->map.boats, placing->idx, &game->map.boats[placing->idx]))
        {
          memcpy(&placing->boat, &all_boats[++placing->idx], sizeof(struct Boat));
        }

        if (placing->idx == COUNT_BOAT)
        {
          return -1;
        }

        if (write(info->fd, placing, sizeof(struct GamePlacingData)) != sizeof(struct GamePlacingData))
        {
          perror("Write");
          return -1;
        }

        return 0;
      }
      return 0;
    }
    case GAME_SHOOTING:
      return 0;
    case GAME_WIN:
      return 0;
    }
  }
    return 0;
  }
  return 0;
}

int main(int argc, char **argv)
{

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

  init_poll(&handler, listen_fd);
  while (1)
  {
    if (poll(handler.fds, handler.allocated, -1) < 0)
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
        int res = handle_connection(&infos[idx]);
        res = res == -1 ? idx : res;
        if (res > 0)
        {
          printf("Gracefully ending connection with %s:%hu\n", infos[res].ip, infos[res].port);
          close(infos[res].fd);
          reset_client_info(&infos[res]);
          handler.fds[res].fd = -1;
        }

        continue;
      }

      int open_idx = find_open_poll(&handler);
      if (open_idx < 0)
      {
        continue;
      }

      struct ClientInfo *info = &infos[open_idx];
      int accepted_fd = accept_connection(listen_fd, info->ip, &info->port);
      info->fd = accepted_fd;
      set_poll_at(&handler, open_idx, accepted_fd);
      fprintf(stdout, "Accepted connection from %s:%hu\n", info->ip, info->port);
    }
  }
}