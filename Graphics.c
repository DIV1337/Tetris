//Code was written by Johannes Rislund

#include <stdio.h>
#include <stdbool.h>

extern bool game_started; //In Tetris.c
extern bool game_over; //In Tetris.c

volatile char* VGA = (volatile char*) 0x08000000;
volatile int* VGA_CTRL = (volatile int*) 0x04000100;
int backbuffer_frame = 0;

// 11x11 sprite with 3 possible shades for every pixel
int TILE_SPRITE[121] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
                         1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//color-arrays containing a dark shade, a medium shade and a light shade
int RED_SHADES[3] = {0b01100000, 0b10100000, 0b11100000};
int ORANGE_SHADES[3] = {0b01100100, 0b10101100, 0b11110000};
int YELLOW_SHADES[3] = {0b01101100, 0b10110100, 0b11111100};
int GREEN_SHADES[3] = {0b00001100, 0b00010100, 0b00011100};
int CYAN_SHADES[3] = {0b00001101, 0b00010110, 0b00011111};
int BLUE_SHADES[3] = {0b00000001, 0b00000010, 0b00000011};
int MAGENTA_SHADES[3] = {0b01100001, 0b10100010, 0b11100011};
int* COLORS[] = {RED_SHADES, ORANGE_SHADES, YELLOW_SHADES, GREEN_SHADES, 
CYAN_SHADES, BLUE_SHADES, MAGENTA_SHADES};

const int BGR_COLOR = 0b01001001;
const int WHITE = 0b11111111;
const int GRAY = 0b10110110;
const int BLACK = 0b0;
const int RED = 0b11100000;

//Array of unsigned ints representing the 5x5 sprite of a text character. 
//Each bit corresponds with 1 pixel. Range in ASCII is 32 - 90
int TEXT_SPRITES[59] = {
    0, 0x401084, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x64A526, 0xF210A6, 0xF11126, 0x741D07, 0x843D29, 0x743C2F, 0x649C2E,
    0x21110F, 0x649926, 0x643926, 0x20080, 0, 0, 0, 0, 0,
    0, 0x94BD26, 0x749D27, 0xE0842E, 0x74A527, 0xF0BC2F, 0x10BC2F, 
    0xE4B42E, 0x94BD29, 0xE2108E, 0x229084, 0x928CA9, 0xF08421, 0x15AFF71,
    0x11CD671, 0xE8C62E, 0x109D27, 0x1E3A526, 0x1969D27, 0xE8382E, 0x42109F,
    0x64A529, 0x452A31, 0xAFD6B1, 0x1151151, 0x421151, 0x1F1111F
};

void set_pixel(int x, int y, int color) {
    y += backbuffer_frame * 240;
    VGA[y*320 + x] = color;
}

void draw_tile(int origin_x, int origin_y, int color_num) {
    for (int x = 0; x < 11; x++) {
        for (int y = 0; y < 11; y++) {
            int* color = COLORS[color_num];
            int shade_num = TILE_SPRITE[y*11 + x];
            int pixel_color = color[shade_num];
            set_pixel(origin_x + x, origin_y + y, pixel_color);
        }
    }
}

void draw_char(int origin_x, int origin_y, char character, int color, int scaled) {
    unsigned int sprite = TEXT_SPRITES[character - 32];
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            int value = (sprite >> (x + y*5)) & 0b1;
            if (value) {
                if (scaled) {
                    set_pixel(origin_x + 2*x, origin_y + 2*y, color);
                    set_pixel(origin_x + 2*x + 1, origin_y + 2*y, color);
                    set_pixel(origin_x + 2*x, origin_y + 2*y + 1, color);
                    set_pixel(origin_x + 2*x + 1, origin_y + 2*y + 1, color);
                } else {
                    set_pixel(origin_x + x, origin_y + y, color);
                }
            }
        }
    }
}

void draw_text(int origin_x, int origin_y, char string[], int color, int scaled) {
    int i = 0;
    int character = string[0];
    //Loop through string until string terminator NUL is reached
    while (character != 0) {
        draw_char(origin_x + i*6 + i*6*scaled, origin_y, character, color, scaled);
        i++;
        character = string[i];
    }
}

void draw_shadowed_text(int x, int y, char string[], int color, int scaled) {
    draw_text(x - 1, y + 1, string, BLACK, scaled);
    draw_text(x, y, string, color, scaled);
}

char digit_to_char(int digit) {
    return 48 + digit;
}

void int_to_string(int num, char string[]) {
    if (num > 99)
        num = 99;
    int ones = num % 10;
    int tens = (num - ones) / 10;
    if (tens == 0) {
        string[1] = 0;
        string[0] = digit_to_char(ones);
    } else {
        string[1] = digit_to_char(ones);
        string[0] = digit_to_char(tens);
    }
}

void draw_score(int score, int high_score) {
    char score_string[3] = {0, 0, 0};
    int_to_string(score, score_string);
    draw_shadowed_text(150, 10, "SCORE: ", WHITE, true);
    draw_shadowed_text(150 + 84, 10, score_string, WHITE, true);
    char high_score_string[3] = {0, 0, 0};
    int_to_string(high_score, high_score_string);
    draw_shadowed_text(150, 26, "HIGH SCORE: ", WHITE, true);
    draw_shadowed_text(150 + 144, 26, high_score_string, WHITE, true);
}

void draw_start_text() {
    draw_shadowed_text(150, 100, "PRESS BUTTON", WHITE, true);
    draw_shadowed_text(178, 115, "TO START", WHITE, true);
}

void draw_controls() {
    draw_text(140, 208, "MOVE:             BUTTON", GRAY, false);
    draw_text(140, 216, "TOGGLE DIRECTION: SWITCH 0", GRAY, false);
    draw_text(140, 224, "ROTATE:           SWITCH 9", GRAY, false);
}

void draw_game_over() {
    draw_shadowed_text(150, 100, "GAME OVER!", RED, true);
    draw_shadowed_text(140, 116, "PRESS BUTTON TO RESTART", WHITE, false);
}

void draw_clearing_row(int origin_x, int origin_y) {
    for (int x = 0; x < 11 * 10; x++) {
        for (int y = 0; y < 11; y++) {
            set_pixel(origin_x + x, origin_y + y, WHITE);
        }
    }
}

//Renders the grid and text
void update_screen(int grid[20][10], int score, int high_score, bool rows_being_cleared[20]) {
    backbuffer_frame = !backbuffer_frame;

    //Fill all pixels with background color
    for (int i = 0; i < 320*240; i++) {
        VGA[i + backbuffer_frame*320*240] = BGR_COLOR; 
    }

    //Fill the grid area with black
    for (int x = 10; x < 120; x++) {
        for (int y = 10; y < 230; y++) {
            set_pixel(x, y, 0);
        }
    }

    //draw all tiles in the grid
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 10; x++) {
            int value = grid[y][x];
            if (value != 0) {
                draw_tile(10 + x*11, 10 + y*11, value - 1);
            }
        }
        if (rows_being_cleared[y] == true) {
            draw_clearing_row(10, 10 + y*11);
        }
    }

    //Draw text
    if (game_started) {
        draw_score(score, high_score);
        draw_controls();
        if (game_over) {
            draw_game_over();
        }
    } else {
        draw_start_text();
    }

    //Change the VGA start address to current frame and tell it to update
    *(VGA_CTRL+1) = (unsigned int) (VGA + backbuffer_frame*320*240);
    *(VGA_CTRL+0) = 0;
}