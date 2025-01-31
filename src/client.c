

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include <sys/param.h>
#include "lib/terminal.h"
#include "lib/graphics.h"
#include "lib/game.h"

int main(void)
{
  struct Boat boat = {0};
  struct TerminalInput input = {0};

  if (setup_terminal() < -1)
  {
    return EXIT_FAILURE;
  }

  boat.length = 4;

  while (1)
  {
    clear_terminal();

    draw_grid();
    draw_boat(&boat);
    fflush(stdout);

    read_input(&input);
    if (input.type == INPUT_TEXT)
    {
      if (input.data.text == 'q')
      {
        break;
      }

      if (input.data.text == 'r')
      {
        rotate_boat(&boat);
      }

      continue;
    }

    switch (input.data.ctrl)
    {
    case CTRL_UP:
      translate_boat(&boat, BOAT_UP);
      break;
    case CTRL_DOWN:
      translate_boat(&boat, BOAT_DOWN);
      break;
    case CTRL_LEFT:
      translate_boat(&boat, BOAT_LEFT);
      break;
    case CTRL_RIGHT:
      translate_boat(&boat, BOAT_RIGHT);
      break;
    }
  }

  clear_terminal();

  return EXIT_SUCCESS;
}
