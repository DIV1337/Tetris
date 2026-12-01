//#include <stdio.h>
#include "Block.h"
#include "Coordinate.h"
#include "BlockLogic.h"
#include "Grid.h"

extern void init_interrupts(void);
extern void update_screen(int[20][10], int);

void updateBlockPosition(Block *block); // initialize

Block *ActiveBlock;
int Grid[20][10];
int score = 0;

Coordinate coords[4];

void clearGrid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            Grid[i][j] = 0;
        }
    }
}

void IsRowClear() {
    for (int i = 0; i < 20; i++) {
        bool isRowFull = true;
        for (int j = 0; j < 10; j++) {
            if (Grid[i][j] == 0) {
                isRowFull = false;
                break;
            }
        }
        if (isRowFull) {
            for (int j = 0; j < 10; j++) {
                ClearDeadPixels(i, j);
                Grid[i][j] = 0;
            }
            RowClearGravity();
            score++;
        }
    }
}

void ClearDeadPixels(int row, int col) {
    for (int j = col; j < 10; j++) {
        if (deadPixels[row][j] != 0) {
            deadPixels[row][j] = 0;
            Grid[row][j] = 0;
        }
    }
}

void readAndUpdateGrid() {
    for (int i = 0; i < deadPixels[0]; i++) {
        for (int j = 0; j < 4; j++) {
            if (deadPixels[i][j] != 0) {
                Grid[i][j] = deadPixels[i][j];
            }
        }
    }
    ActiveBlock = FindActiveBlock();
    GetBlockCoordinates(ActiveBlock, coords); // Get coords for the dead block
    Grid[coords[0].y][coords[0].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[coords[1].y][coords[1].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[coords[2].y][coords[2].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[coords[3].y][coords[3].x] = ActiveBlock->type; // Mark the pixel as dead
}

//Called from Interrupts.c every second.
//Should move all "dead" tiles down if it's empty underneath,
//and should move the player's block down if nothing obstructs it.
void game_update() {

    IsRowClear();

    if (BlockArray[BlockArraySize - 1].isDead) {
        spawnBlock();
    }

    clearGrid();
    readAndUpdateGrid();

    for (int i = 0; i < BlockArraySize; i++) {
        updateBlockPosition(&BlockArray[i]);
        clearGrid();
        readAndUpdateGrid();
    }

    update_screen(Grid, score);
}

//Called from Interrupts.c upon a button press, direction is the state of switch #1
//This should try to move the player's block left/right and send the updated grid to update_screen()
//This happens instantly rather than waiting for the next game_update.
void move(int direction) {
    MoveActiveBlock(direction);

    clearGrid();
    readAndUpdateGrid();

    update_screen(Grid, score);
}

//Start of the whole program
int main() {
    spawnBlock();

    init_interrupts(); //Starts the timer and begins listening for button input
}