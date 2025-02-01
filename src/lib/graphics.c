#include "graphics.h"

char int_to_letter(int s)
{
  return (char)s + 64;
}

void draw_grid(void)
{
  for (int x = 0; x < X_SCALE * GRID_SIZE + 1; x++)
  {
    for (int y = 0; y < Y_SCALE * GRID_SIZE + 1; y++)
    {
      if (x % X_SCALE == 0 && y % Y_SCALE == 0)
      {
        if (x == 0 && y == 0)
        {
          draw_at(x, y, ' ');
        }

        else if (x == 0)
        {
          draw_at(x, y, int_to_letter(y / Y_SCALE));
        }

        else if (y == 0)
        {
          draw_at(x, y, int_to_letter(x / X_SCALE));
        }

        else
        {
          draw_at(x, y, ' ');
        }
      }

      else if (x % X_SCALE == 1)
      {
        draw_at(x, y, '-');
      }

      else if (y % Y_SCALE <= 1)
      {
        draw_at(x, y, '|');
      }
    }
  }
}

void draw_boat(const struct Boat *boat)
{
  for (int l = 0; l < boat->length; l++)
  {
    switch (boat->rot)
    {
    case BOAT_VERTICAL:
      draw_at(X_SCALE * (boat->x + l + 1), Y_SCALE * (boat->y + 1), 'o');
      break;

    case BOAT_HORIZONTAL:
      draw_at(X_SCALE * (boat->x + 1), Y_SCALE * (boat->y + l + 1), 'o');
      break;
    }
  }
}

void print_message(char *message)
{
  print_line(X_SCALE * GRID_SIZE + 2, message);
}