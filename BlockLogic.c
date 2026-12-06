//Most code was written by Martin Blomström

#include <stdlib.h>
#include "Block.h"
#include "Coordinate.h"
#include "BlockLogic.h"
#include <stdio.h>

Block block;
int dead_pixels[20][10] = {0};
Coordinate coords[4];

int rand_seed = 0;

//Pseudo random number generator algorithm taken from the internet
int rand() {
  rand_seed = (1103515245 * rand_seed + 12345);
  if (rand_seed < 0) {
    rand_seed = -rand_seed;
  }
  return rand_seed;
}

void spawn_block(void)
{
    int type = (rand() % 7) + 1;
    block = (Block) {6, 0, type, 0, {{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}}, false};
}

Block *get_active_block() {
    return &block;
}

void get_block_coordinates(Coordinate coords[4])
{
    Block *block = get_active_block();
    switch (block->type) {

        case 1: // O-block
            block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};
            block->lowestPoints[1] = (Coordinate){block->x,     block->y + 1};
            block->lowestPoints[2] = (Coordinate){-1, -1};
            block->lowestPoints[3] = (Coordinate){-1, -1};
            switch (block->rotation) {
                case 0:
                case 90:
                case 180:
                case 270:
                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x,     block->y};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 1};
                    break;

                default:
                    return;
            }
            break;

        case 2: // I-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){block->x + 1, block->y + 1};
            
                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x + 1, block->y + 1};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x, block->y + 3};
                    block->lowestPoints[1] = (Coordinate){-1, -1};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x, block->y};
                    coords[1] = (Coordinate){block->x, block->y + 1};
                    coords[2] = (Coordinate){block->x, block->y + 2};
                    coords[3] = (Coordinate){block->x, block->y + 3};
                    break;

                case 180:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 2};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 2};
                    block->lowestPoints[3] = (Coordinate){block->x + 1, block->y + 2};

                    coords[0] = (Coordinate){block->x - 2, block->y + 2};
                    coords[1] = (Coordinate){block->x - 1, block->y + 2};
                    coords[2] = (Coordinate){block->x,     block->y + 2};
                    coords[3] = (Coordinate){block->x + 1, block->y + 2};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 3};
                    block->lowestPoints[1] = (Coordinate){-1, -1};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};


                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x - 1, block->y + 3};
                    break;

                default:
                    return;
            }
            break;

        case 3: // T-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 2, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 1};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x,     block->y + 1};
                    break;

                case 180:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x - 1, block->y + 2};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x - 2, block->y + 1};
                    break;

                default:
                    return;
            }
            break;

        case 4: // L-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};
                    
                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x,     block->y + 2};
                    break;

                case 180:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x - 2, block->y + 2};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x - 2, block->y + 2};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};    
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x - 2, block->y};
                    break;

                default:
                    return;
            }
            break;

        case 5: // J-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x - 2, block->y};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};
                    
                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x,     block->y};
                    break;

                case 180:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 2};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y + 1};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 2};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[1] = (Coordinate){block->x - 2, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 2};
                    coords[3] = (Coordinate){block->x - 2, block->y + 2};
                    break;

                default:
                    return;
            }
            break;

        case 6: // S-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 1};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x,     block->y};
                    coords[1] = (Coordinate){block->x,     block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x - 1, block->y + 2};
                    break;

                case 180:
                    block->lowestPoints[0] = (Coordinate){block->x - 2, block->y};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 1};
                    block->lowestPoints[2] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 2, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 1};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x,     block->y + 1};
                    block->lowestPoints[1] = (Coordinate){block->x - 1, block->y + 2};
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x,     block->y};
                    coords[1] = (Coordinate){block->x,     block->y + 1};
                    coords[2] = (Coordinate){block->x - 1, block->y + 1};
                    coords[3] = (Coordinate){block->x - 1, block->y + 2};
                    break;

                default:
                    return;
            }
            break;

        case 7: // Z-block
            switch (block->rotation) {
                case 0:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};    
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y};    
                    block->lowestPoints[2] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x,     block->y};
                    coords[2] = (Coordinate){block->x - 2, block->y + 1};
                    coords[3] = (Coordinate){block->x - 1, block->y + 1};
                    break;

                case 90:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};    
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y + 2};  
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 2};
                    break;

                case 180:
                   block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};    
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y};    
                    block->lowestPoints[2] = (Coordinate){block->x - 2, block->y + 1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x,     block->y};
                    coords[2] = (Coordinate){block->x - 2, block->y + 1};
                    coords[3] = (Coordinate){block->x - 1, block->y + 1};
                    break;

                case 270:
                    block->lowestPoints[0] = (Coordinate){block->x - 1, block->y + 1};    
                    block->lowestPoints[1] = (Coordinate){block->x,     block->y + 2};  
                    block->lowestPoints[2] = (Coordinate){-1, -1};
                    block->lowestPoints[3] = (Coordinate){-1, -1};

                    coords[0] = (Coordinate){block->x - 1, block->y};
                    coords[1] = (Coordinate){block->x - 1, block->y + 1};
                    coords[2] = (Coordinate){block->x,     block->y + 1};
                    coords[3] = (Coordinate){block->x,     block->y + 2};
                    break;

                default:
                    return;
            }
            break;

        default:
            return;
    }
}

//Moves the block down if possible.
//Returns true if block lands at the top, meaning game is over
int update_block_position() {
    Block *block = get_active_block();

    // Don't move blocks that have already landed
    if (block->isDead) {
        return false;
    }

    for (int i = 0; i < 4; i++) {

        int x = block->lowestPoints[i].x;
        int y = block->lowestPoints[i].y;

        if (x == -1 && y == -1)
            continue;

        //Hit bottom
        if (y + 1 >= 20) {
            get_block_coordinates(coords); // Get coords for the dead block
            dead_pixels[coords[0].y][coords[0].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[1].y][coords[1].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[2].y][coords[2].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[3].y][coords[3].x] = block->type; // Mark the pixel as dead
            block->isDead = true;
            return false;
        }

        //Landed on a pixel
        if (dead_pixels[y + 1][x] != 0) {
            block->isDead = true;
            get_block_coordinates(coords); // Get coords for the dead block
            dead_pixels[coords[0].y][coords[0].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[1].y][coords[1].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[2].y][coords[2].x] = block->type; // Mark the pixel as dead
            dead_pixels[coords[3].y][coords[3].x] = block->type; // Mark the pixel as dead
            //Return game over if block is at the top
            if (block->y == 0) {
                return true;
            }
            return false;
        }
    }
    block->y++;
    return false;
}

void try_to_move(int Left0Right1) {
    Block *active_block = get_active_block();

    get_block_coordinates(coords);
    bool left_valid = true;
    bool right_valid = true;
    for (int i = 0; i < 4; i++) {
        int x = coords[i].x;
        int y = coords[i].y;
        if (dead_pixels[y][x - 1] != 0 || x <= 0) {
            left_valid = false;
        }
        if (dead_pixels[y][x + 1] != 0 || x >= 9) {
            right_valid = false;
        }
    }

    if (Left0Right1 == 0 && left_valid) {
        active_block->x--;
    } else if (Left0Right1 == 1 && right_valid) {
        active_block->x++;
    }
}

void try_to_rotate() {
    Block *active_block = get_active_block();
    int original_rotation = active_block->rotation;
    active_block->rotation = (active_block->rotation + 90) % 360;

    get_block_coordinates(coords);

    for (int i = 0; i < 4; i++) {
        int x = coords[i].x;
        int y = coords[i].y;

        if (x < 0 || x >= 10 || y < 0 || y >= 20 || dead_pixels[y][x] != 0) {
            active_block->rotation = original_rotation;
            get_block_coordinates(coords);
        }
    }
}

void row_clear_gravity(int row) {
    for (int y = row; y > 1; y--) {
        for (int x = 0; x < 10; x++) {
            dead_pixels[y][x] = dead_pixels[y-1][x];
        }
    }
}