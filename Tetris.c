//Written by both, mostly by Martin Blomström

#include "Block.h"
#include "Coordinate.h"
#include "BlockLogic.h"

extern void init_interrupts(void); //In Interrupts.c
extern void update_screen(int[20][10], int, int, bool[20]); //In Graphics.c
extern int time_elapsed; //In Interrupts.c

bool game_started = false;
bool game_over = false;
int score = 0;
int high_score = 0;
Block *active_block;
Coordinate active_coords[4];
int grid[20][10] = {0};
bool rows_being_cleared[20] = {false};

void clear_grid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }
}

void clear_dead_pixels() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            dead_pixels[i][j] = 0;
        }
    }
}

void clear_dead_pixel_row(int row) {
    for (int j = 0; j < 10; j++) {
        dead_pixels[row][j] = 0;
    }
}

void is_row_clear() {
    bool any_row_clear = false;
    for (int y = 0; y < 20; y++) {
        if (rows_being_cleared[y] == 1) {
            rows_being_cleared[y] = 0;
            clear_dead_pixel_row(y);
            row_clear_gravity(y);
            score++;
            spawn_block();
        } else {
            bool is_row_full = true;
            for (int x = 0; x < 10; x++) {
                if (grid[y][x] == 0) {
                    is_row_full = false;
                    break;
                }
            }
            if (is_row_full) {
                any_row_clear = true;
                rows_being_cleared[y] = 1;
            }
        }
    }
    if (!any_row_clear) {
        spawn_block();
    }
}

void read_and_update_grid() {
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 10; x++) {
            if (dead_pixels[y][x] != 0) {
                grid[y][x] = dead_pixels[y][x];
            }
        }
    }
    get_block_coordinates(active_coords);
    active_block = get_active_block();
    for (int i = 0; i < 4; i++) {
        grid[active_coords[i].y][active_coords[i].x] = active_block->type;
    }
}

void game_update() {
    if (!game_started) {
        rand_seed = time_elapsed;
        spawn_block();
        game_started = true;
    }
    if (!game_over) {
        if ((*get_active_block()).isDead) {
            is_row_clear();
        }

        clear_grid();
        read_and_update_grid();

        game_over = update_block_position();
        clear_grid();
        read_and_update_grid();

        update_screen(grid, score, high_score, rows_being_cleared);
    }
}

//Called upon button press, direction depends on switch 0
void move(int direction) {
    try_to_move(direction);

    clear_grid();
    read_and_update_grid();

    update_screen(grid, score, high_score, rows_being_cleared);
}

//Called when switch 10 is flipped
void rotate() {
    try_to_rotate();

    clear_grid();
    read_and_update_grid();

    update_screen(grid, score, high_score, rows_being_cleared);
}

//Called upon button press after game over
void restart() {
    clear_grid();
    clear_dead_pixels();
    game_over = false;
    game_started = false;
    if (score > high_score) {
        high_score = score;
    }
    score = 0;
}

//Start of the whole program
int main() {

    update_screen(grid, score, high_score, rows_being_cleared);

    //Starts the timer and begins listening for input
    init_interrupts();
}