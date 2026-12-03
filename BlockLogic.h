#ifndef BLOCKLOGIC_H
#define BLOCKLOGIC_H

#include "Block.h"
#include "Coordinate.h"

extern int deadPixels[20][10];
extern Block *FindActiveBlock(void);
extern int rand_seed;

void spawnBlock(void);
void GetBlockCoordinates(Block *block, Coordinate coords[4]);
void MoveActiveBlock(int direction);
void RowClearGravity(int row);

#endif