#ifndef BLOCKLOGIC_H
#define BLOCKLOGIC_H

#include "Block.h"
#include "Coordinate.h"

#define MAX_BLOCKS 100

extern int BlockArraySize;
extern Block BlockArray[MAX_BLOCKS];
extern int deadPixels[20][10];
extern Block *FindActiveBlock(void);

void spawnBlock(void);
void GetBlockCoordinates(Block *block, Coordinate coords[4]);
void MoveActiveBlock(int direction);
void RowClearGravity(void);

#endif