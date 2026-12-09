#ifndef C8EM_H
#define C8EM_H

#include <stdint.h>
typedef struct Chip8 {
    uint8_t memory[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t pc;
    uint16_t stack[16];
    uint8_t sp;
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t keypad[16];
    uint8_t gfx[64 * 32];
} Chip8_t;

void chip8_init(Chip8_t *chip8);
int chip8_load_rom(Chip8_t *chip8, const char *filename);
void chip8_cycle(Chip8_t *chip8);
#endif