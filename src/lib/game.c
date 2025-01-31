#include "game.h"

int has_boat(const struct Boat *boat, int x, int y)
{
  switch (boat->rot)
  {
  case BOAT_VERTICAL:
    return x == boat->x && y >= boat->y && y < boat->y + boat->length;
  case BOAT_HORIZONTAL:
    return y == boat->y && x >= boat->x && x < boat->x + boat->length;
  default:
    return 0;
  }
}

void translate_boat(struct Boat *boat, enum BoatTranslation translation)
{
  switch (translation)
  {
  case BOAT_UP:
    boat->x = boat->x > 0 ? boat->x - 1 : boat->x;
    return;
  case BOAT_DOWN:
    switch (boat->rot)
    {
    case BOAT_HORIZONTAL:
      boat->x = boat->x < GRID_SIZE - 1 ? boat->x + 1 : boat->x;
      return;
    case BOAT_VERTICAL:
      boat->x = boat->x + boat->length < GRID_SIZE ? boat->x + 1 : boat->x;
      return;
    }
    return;
  case BOAT_LEFT:
    boat->y = boat->y > 0 ? boat->y - 1 : boat->y;
    return;
  case BOAT_RIGHT:
    switch (boat->rot)
    {
    case BOAT_HORIZONTAL:
      boat->y = boat->y + boat->length < GRID_SIZE ? boat->y + 1 : boat->y;
      return;
    case BOAT_VERTICAL:
      boat->y = boat->y < GRID_SIZE - 1 ? boat->y + 1 : boat->y;
      return;
    }
    return;
  }
}

void rotate_boat(struct Boat *boat)
{
  switch (boat->rot)
  {
  case BOAT_HORIZONTAL:
    boat->rot = boat->x + boat->length <= GRID_SIZE ? BOAT_VERTICAL : BOAT_HORIZONTAL;
    return;
  case BOAT_VERTICAL:
    boat->rot = boat->y + boat->length <= GRID_SIZE ? BOAT_HORIZONTAL : BOAT_VERTICAL;
    return;
  }
}