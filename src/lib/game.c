#include "game.h"

int has_boat(const struct Boat *boat, int x, int y)
{
  switch (boat->rot)
  {
  case BOAT_VERTICAL:
    return x == boat->x &&
           y >= boat->y &&
           y < boat->y + boat->length;
  case BOAT_HORIZONTAL:
    return y == boat->y &&
           x >= boat->x &&
           x < boat->x + boat->length;
  default:
    return 0;
  }
}

int is_within_bound(const struct Boat *boat)
{
  switch (boat->rot)
  {
  case BOAT_HORIZONTAL:
    return boat->y >= 0 &&
           boat->y + boat->length <= GRID_SIZE &&
           boat->x >= 0 &&
           boat->x <= GRID_SIZE;
  case BOAT_VERTICAL:
    return boat->x >= 0 &&
           boat->x + boat->length <= GRID_SIZE &&
           boat->y >= 0 &&
           boat->y <= GRID_SIZE;
  }
  return 0;
}

int has_collision(const struct Boat *other, const struct Boat *boat)
{

  if (other->rot == boat->rot)
  {
    switch (other->rot)
    {
    case BOAT_VERTICAL:
      return boat->y == other->y &&
             (other->x - boat->x > 0 ? other->x - boat->x < boat->length
                                     : boat->x - other->x < other->length);

    case BOAT_HORIZONTAL:

      return boat->x == other->x &&
             (other->y - boat->y > 0 ? other->y - boat->y < boat->length
                                     : boat->y - other->y < other->length);
    }
  }

  switch (other->rot)
  {
  case BOAT_VERTICAL:
    return other->y >= boat->y &&
           other->y < boat->y + boat->length &&
           other->x + other->length > boat->x &&
           other->x <= boat->x;

  case BOAT_HORIZONTAL:
    return boat->y >= other->y &&
           boat->y < other->y + other->length &&
           boat->x + boat->length > other->x &&
           boat->x <= other->x;
  }

  return 0;
}

int has_valid_position(const struct Boat *boats, int n, const struct Boat *boat)
{
  if (!is_within_bound(boat))
  {
    return 0;
  }

  for (int idx = 0; idx <= n; idx++)
  {
    if (&boats[idx] == boat)
    {
      continue;
    }
    if (has_collision(&boats[idx], boat))
    {
      return 0;
    }
  }

  return 1;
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