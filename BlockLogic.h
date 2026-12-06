#ifndef BLOCKLOGIC_H
#define BLOCKLOGIC_H

#include "Block.h"
#include "Coordinate.h"

extern int dead_pixels[20][10];
extern Block *get_active_block(void);
extern int rand_seed;

void spawn_block(void);
void get_block_coordinates(Coordinate coords[4]);
int update_block_position();
void try_to_move(int direction);
void try_to_rotate();
void row_clear_gravity(int row);

#endif