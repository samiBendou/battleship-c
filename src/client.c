

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include <sys/param.h>
#include <argp.h>

#include "client.h"

#include "lib/network.h"
#include "lib/terminal.h"
#include "lib/graphics.h"
#include "lib/game.h"
#include "lib/network.h"

const char *argp_program_version = "battleship-client 0.1";
const char *argp_program_bug_address = "sbdh75@gmail.com";

static char doc[] = "Online battleship game.";
static char args_doc[] = "";
static struct argp_option options[] = {
    {"username", 'u', NULL, 0, "Public username.", 0},
    {"address", 'a', NULL, 0, "IP Address of the server.", 0},
    {"port", 'p', NULL, 0, "Port of the server.", 0},
    {0}};

static error_t parse_opt(int key, char *_arg, struct argp_state *state)
{
  _arg = _arg;
  struct ClientArgs *args = state->input;
  char *value = state->argv[state->next];

  switch (key)
  {
  case 'u':
    strncpy(args->username, value, USERNAME_SIZE);
    args->username[USERNAME_SIZE] = '\0';
    return 0;
  case 'a':
    strncpy(args->server_ip, value, IP_SIZE);
    args->server_ip[IP_SIZE] = '\0';
    return 0;
  case 'p':
    args->server_port = atoi(value);
    return 0;
  case ARGP_KEY_ARG:
    return 0;
  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

int parse_args(int argc, char **argv, struct ClientArgs *args)
{
  strcpy(args->server_ip, "127.0.0.1");
  strcpy(args->username, "");
  args->server_port = DEFAULT_SERVER_PORT;

  static struct argp argp = {options, parse_opt, args_doc, doc, 0, 0, 0};

  if (argp_parse(&argp, argc, argv, 0, 0, args) != 0)
  {
    perror("Argparse");
    return -1;
  }

  return 0;
}

int matchmaking(int fd, char *your_name, char *opponent_name)
{
  if (write(fd, your_name, USERNAME_SIZE + 1) != USERNAME_SIZE + 1)
  {
    perror("Write");
    return -1;
  }

  fprintf(stdout, "Waiting for an opponent...\n");

  if (read(fd, opponent_name, USERNAME_SIZE + 1) != USERNAME_SIZE + 1)
  {
    perror("Read");
    return -1;
  }
  char ack = 'a';
  if (write(fd, &ack, 1) != 1)
  {
    perror("Write");
    return -1;
  }

  opponent_name[USERNAME_SIZE] = '\0';
  fprintf(stdout, "Found an opponent: %s!\n", opponent_name);
  return 0;
}

int main(int argc, char **argv)
{
  struct ClientArgs args;

  if (parse_args(argc, argv, &args) < 0)
  {
    return EXIT_FAILURE;
  }

  if (setup_terminal() < 0)
  {
    reset_terminal();
    return EXIT_FAILURE;
  }

  printf("Connecting to %s:%d...\n", args.server_ip, args.server_port);
  int connect_fd = connect_client(args.server_ip, args.server_port);
  if (connect_fd < 0)
  {
    reset_terminal();
    return EXIT_FAILURE;
  }

  char opponent_name[USERNAME_SIZE + 1] = "";
  if (matchmaking(connect_fd, args.username, opponent_name) < 0)
  {
    close(connect_fd);
    reset_terminal();
    return EXIT_FAILURE;
  }

  struct Boat boats[COUNT_BOAT] = {0};
  struct TerminalInput input = {0};

  char ack = 'a';
  if (write(connect_fd, &ack, 1) != 1)
  {
    perror("Write");
    return EXIT_FAILURE;
  }

  struct GamePlacingData placing = {0};
  while (1)
  {

    if (read(connect_fd, &placing, sizeof(struct GamePlacingData)) != sizeof(struct GamePlacingData))
    {
      perror("Read");
      return EXIT_FAILURE;
    }

    struct Boat *boat = &boats[placing.idx];
    memcpy(boat, &placing.boat, sizeof(struct Boat));
    while (1)
    {
      clear_terminal();

      draw_grid();
      for (int idx = 0; idx <= placing.idx; idx++)
      {
        draw_boat(&boats[idx]);
      }
      fflush(stdout);

      read_input(&input);
      if (input.type == INPUT_TEXT)
      {

        if (input.data.text == 'q')
        {
          return EXIT_SUCCESS;
        }

        if (input.data.text == 'r')
        {
          rotate_boat(boat);
          continue;
        }

        if (input.data.text == 'w')
        {
          if (!has_valid_position(boats, placing.idx, boat))
          {
            continue;
          }

          if (write(connect_fd, boat, sizeof(struct Boat)) != sizeof(struct Boat))
          {
            perror("Write");
            return EXIT_FAILURE;
          }

          break;
        }

        continue;
      }

      switch (input.data.ctrl)
      {
      case CTRL_UP:
        translate_boat(boat, BOAT_UP);
        break;
      case CTRL_DOWN:
        translate_boat(boat, BOAT_DOWN);
        break;
      case CTRL_LEFT:
        translate_boat(boat, BOAT_LEFT);
        break;
      case CTRL_RIGHT:
        translate_boat(boat, BOAT_RIGHT);
        break;
      }
    }
  }

  reset_terminal();

  return EXIT_SUCCESS;
}
