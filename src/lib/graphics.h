#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "game.h"
#include "terminal.h"

#define X_SCALE 2
#define Y_SCALE 4

void draw_grid(void);
void draw_boat(const struct Boat *boat);
void print_message(char *message);
#endif
