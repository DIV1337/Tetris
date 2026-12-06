//Written by Johannes Rislund

#include <stdbool.h>

//In boot.S
extern void enable_interrupts(void);
//In Tetris.c
extern void game_update(void);
extern void move(int);
extern void rotate(void);
extern void restart(void);
extern bool game_started;
extern bool game_over;

const int TIMER_PERIOD = 30000; // 1 millisecond
const int GAME_UPDATE_INTERVAL = 500; // ms between each game update.
int timeout_counter = 0;
int time_elapsed = 0;
int last_rotation_time = 0;

bool button_down = false;
const volatile int* SWITCHES = (volatile int*) 0x04000010;

void init_interrupts(void) {
    //Set the timer period
    volatile short* periodl = (volatile short*) 0x04000028;
    volatile short* periodh = (volatile short*) 0x0400002C;
    *periodl = (TIMER_PERIOD - 1) & 0xFFFF;
    *periodh = (TIMER_PERIOD - 1) >> 16;

    //Enable interrupts in timer
    volatile short* timer_ctrl = (volatile short*) 0x04000024;
    *timer_ctrl = 0b111;

    //Enable interrupts in button
    volatile int* btn_interrupt_mask = (volatile int*) 0x040000d8;
    *btn_interrupt_mask = 0b1;

    //Enable interrupts in switches, from switch 10
    volatile int* sw_interrupt_mask = (volatile int*) 0x04000018;
    *sw_interrupt_mask = 0b1000000000;

    enable_interrupts(); // Function in boot.S
}

void handle_interrupt(unsigned cause) {  
    if (cause == 16) {
        volatile short* timer = (volatile short*) 0x04000020;
        *timer = 0; //Acknowledges the IRQ

        if (++timeout_counter == GAME_UPDATE_INTERVAL) { 
            timeout_counter = 0;
            if (game_started)
                game_update();
        }
        time_elapsed++;
    }
    if (cause == 17) {
        volatile int* sw_edgecapture = (volatile int*) 0x0400001c;
        *sw_edgecapture = 0; //Acknowledges the IRQ
        if (game_started) {
            if (time_elapsed > last_rotation_time) {
                rotate();
                last_rotation_time = time_elapsed;
            }
        }
    }
    if (cause == 18) {
        button_down = !button_down;
        volatile int* btn_edgecapture = (volatile int*) 0x040000dc;
        *btn_edgecapture = 0; //Acknowledges the IRQ
        if (button_down) {
            if (game_started) {
                if (game_over) {
                    restart();
                    game_update();
                } else {
                    move(*SWITCHES & 0b1);
                }
            } else {
                game_update();
            }
        }
    }
}