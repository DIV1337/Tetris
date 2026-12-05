//#include <stdio.h>
#include "Block.h"
#include "Coordinate.h"
#include "BlockLogic.h"
#include "Grid.h"

//extern void print(const char*); // for debugging
//extern void print_dec(unsigned int); // for debugging
//extern void toggle_leds(void); // for debugging
extern int rand();

extern void init_interrupts(void);
extern void update_screen(int[20][10], int, int[20]);

extern int time_elapsed;

void updateBlockPosition(Block *block); // initialize

bool game_started = false;
Block *ActiveBlock;
int Grid[20][10] = {0};
int score = 0;
int rows_being_cleared[20] = {0};

Coordinate active_coords[4];

void clearGrid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            Grid[i][j] = 0;
        }
    }
}

void ClearDeadPixels(int row) {
    for (int j = 0; j < 10; j++) {
        deadPixels[row][j] = 0;
    }
}

void IsRowClear() {
    bool anyRowClear = false;
    for (int y = 0; y < 20; y++) {
        if (rows_being_cleared[y] == 1) {
            rows_being_cleared[y] = 0;
            ClearDeadPixels(y);
            RowClearGravity(y);
            score++;
            spawnBlock();
        } else {
            bool isRowFull = true;
            for (int x = 0; x < 10; x++) {
                if (Grid[y][x] == 0) {
                    isRowFull = false;
                    break;
                }
            }
            if (isRowFull) {
                anyRowClear = true;
                rows_being_cleared[y] = 1;
            }
        }
    }
    if (!anyRowClear) {
        spawnBlock();
    }
}

void readAndUpdateGrid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            if (deadPixels[i][j] != 0) {
                Grid[i][j] = deadPixels[i][j];
            }
        }
    }
    ActiveBlock = FindActiveBlock();
    GetBlockCoordinates(ActiveBlock, active_coords); // Get coords for the dead block
    Grid[active_coords[0].y][active_coords[0].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[active_coords[1].y][active_coords[1].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[active_coords[2].y][active_coords[2].x] = ActiveBlock->type; // Mark the pixel as dead
    Grid[active_coords[3].y][active_coords[3].x] = ActiveBlock->type; // Mark the pixel as dead
}

//Called from Interrupts.c every second.
//Should move all "dead" tiles down if it's empty underneath,
//and should move the player's block down if nothing obstructs it.
void game_update() {
    if (!game_started) {
        rand_seed = time_elapsed;
        spawnBlock();
        game_started = true;
    }
    if ((*FindActiveBlock()).isDead) {
        IsRowClear();
    }

    clearGrid();
    readAndUpdateGrid();

    updateBlockPosition(FindActiveBlock());
    clearGrid();
    readAndUpdateGrid();

    update_screen(Grid, score, rows_being_cleared);
}

//Called from Interrupts.c upon a button press, direction is the state of switch #1
//This should try to move the player's block left/right and send the updated grid to update_screen()
//This happens instantly rather than waiting for the next game_update.
void move(int direction) {

    MoveActiveBlock(direction);

    clearGrid();
    readAndUpdateGrid();

    update_screen(Grid, score, rows_being_cleared);
}

void RotateActiveBlock() {
    ActiveBlock = FindActiveBlock();
    if (!BlockCanRotate(ActiveBlock)) {
        ActiveBlock->rotation = (ActiveBlock->rotation + 90) % 360;
    }
    ActiveBlock->rotation = (ActiveBlock->rotation + 90) % 360;

    clearGrid();
    readAndUpdateGrid();

    update_screen(Grid, score, rows_being_cleared);
}

bool BlockCanRotate(Block *activeBlock) {
    int originalRotation = activeBlock->rotation;
    activeBlock->rotation = (activeBlock->rotation + 90) % 360;

    GetBlockCoordinates(activeBlock, active_coords); // Try rotating active block

    for (int i = 0; i < 4; i++) { // Check for colission with new rotation
        int x = active_coords[i].x;
        int y = active_coords[i].y;

        if (x < 0 || x >= 10 || y < 0 || y >= 20 || Grid[y][x] != 0) {
            activeBlock->rotation = originalRotation;
            return false;
        }
    }

    activeBlock->rotation = originalRotation; // Revert rotation back to original
    return true;
}

//Start of the whole program
int main() {

    update_screen(Grid, score, rows_being_cleared);

    init_interrupts(); //Starts the timer and begins listening for button input
}