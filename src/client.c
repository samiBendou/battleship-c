

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include <sys/param.h>
#include "lib/terminal.h"

int main(void)
{
  int object[2] = {0, 0};
  struct TerminalInput input = {0};

  if (setup_terminal() < -1)
  {
    return EXIT_FAILURE;
  }

  while (1)
  {
    read_input(&input);
    if (input.type == INPUT_TEXT)
    {
      if (input.data.text == 'q')
      {
        break;
      }
      continue;
    }

    switch (input.data.ctrl)
    {
    case CTRL_UP:
      object[1] = object[1] > 0 ? object[1] - 1 : object[1];
      break;
    case CTRL_DOWN:
      object[1] = object[1] + 1;
      break;
    case CTRL_LEFT:
      object[0] = object[0] > 0 ? object[0] - 1 : object[0];
      break;
    case CTRL_RIGHT:
      object[0] = object[0] + 1;
      break;
    }

    clear_terminal();
    draw_at(object[1], object[0], 'o');
    fflush(stdout);
  }

  return EXIT_SUCCESS;
}
