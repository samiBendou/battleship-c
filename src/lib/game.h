#ifndef GAME_H
#define GAME_H

#include <stdlib.h>

#define GRID_SIZE 10

#define COUNT_BOAT 10

enum BoatRotation
{
  BOAT_VERTICAL = 0,
  BOAT_HORIZONTAL
};

enum BoatTranslation
{
  BOAT_UP = 0,
  BOAT_DOWN,
  BOAT_LEFT,
  BOAT_RIGHT
};

struct Boat
{
  int x;
  int y;
  int length;
  enum BoatRotation rot;
};

struct Coordinates
{
  int x;
  int y;
};

enum GameStateType
{
  GAME_PLACING = 0,
  GAME_SHOOTING,
  GAME_WIN,
};

struct GamePlacingData
{
  int idx;
  struct Boat boat;
};

union GameStateData
{
  struct GamePlacingData placing;
};

struct GameMap
{
  struct Boat boats[COUNT_BOAT];
  struct Coordinates shoots[GRID_SIZE * GRID_SIZE];
};

struct GameState
{
  enum GameStateType type;
  union GameStateData data;
  struct GameMap map;
};

static const struct Boat all_boats[COUNT_BOAT] = {
    {0, 0, 2, BOAT_VERTICAL},
    {0, 0, 2, BOAT_VERTICAL},
    {0, 0, 2, BOAT_VERTICAL},
    {0, 0, 2, BOAT_VERTICAL},
    {0, 0, 3, BOAT_VERTICAL},
    {0, 0, 3, BOAT_VERTICAL},
    {0, 0, 3, BOAT_VERTICAL},
    {0, 0, 4, BOAT_VERTICAL},
    {0, 0, 4, BOAT_VERTICAL},
    {0, 0, 5, BOAT_VERTICAL},
};

int has_boat(const struct Boat *boat, int x, int y);
void rotate_boat(struct Boat *boat);
void translate_boat(struct Boat *boat, enum BoatTranslation translation);
int is_within_bound(const struct Boat *boat);
int has_collision(const struct Boat *other, const struct Boat *boat);
int has_valid_position(const struct Boat *boats, int n, const struct Boat *boat);

#endif
