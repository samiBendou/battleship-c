#ifndef GAME_H
#define GAME_H

#define GRID_SIZE 10
#define X_SCALE 2
#define Y_SCALE 4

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

int has_boat(const struct Boat *boat, int x, int y);
void rotate_boat(struct Boat *boat);
void translate_boat(struct Boat *boat, enum BoatTranslation translation);

#endif
