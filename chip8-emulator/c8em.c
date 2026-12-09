#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "c8em.h"

void chip8_init(Chip8_t *chip8) {
    // Wipe entire struct to 0
    memset(chip8, 0, sizeof(Chip8_t));

    // Set program counter to 0x200 (starting address)
    chip8->pc = 0x200;

    // fontset
    uint8_t fontset[80] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    // copy 80b fontset (sizeof(fontset)) into memory[0x000..0x04F]
    memcpy(chip8->memory, fontset, sizeof(fontset));
}
int chip8_load_rom(Chip8_t *chip8, const char *filename) {
    FILE *rom = fopen(filename, "rb");
    if (rom == NULL) {
        return -1;
    }

    fseek(rom, 0, SEEK_END);
    long rom_size = ftell(rom);
    rewind(rom);

    if (rom_size > (4096 - 0x200)) {
        fclose(rom);
        return -1;
    }

    fread(&chip8->memory[0x200], 1, rom_size, rom);
    fclose(rom);
    return 0;
}
void chip8_cycle(Chip8_t *chip8) {
    // Fetch 16bt opcode
    uint16_t opcode = (chip8->memory[chip8->pc] << 8) | chip8->memory[chip8->pc + 1];
    // advance pc by 2b
    chip8->pc += 2;

    // Decode 5 common vars
    uint8_t X = (opcode & 0x0F00) >> 8; // 2nd hex digit
    uint8_t Y = (opcode & 0x00F0) >> 4; // 3rd hex digit
    uint8_t N = opcode & 0x000F; // last hex digit
    uint8_t NN = opcode & 0x00FF; // last 2 hex digits
    uint16_t NNN = opcode & 0x0FFF; // last 3 hex digits

    // Single digit cases
    switch(opcode & 0xF000) {
        // Case 0x0000 - 00NN
        case 0x0000:
            switch(NN) {
                // 0x00E0 - 00E0 - Clear screen
                case 0xE0:
                    memset(chip8->gfx, 0, sizeof(chip8->gfx));
                    break;
                // 0x00EE - 00EE - Return from subroutine
                case 0xEE:
                    chip8->sp--;
                    chip8->pc = chip8->stack[chip8->sp];
                    break;
            }
            break;
        // Case 0x1000 - 1NNN - Jump
        case 0x1000:
            chip8->pc = NNN;
            break;
        // Case 0x2000 - 2NNN - Call Subroutine
        case 0x2000:
            // save current return address to stack - increment - then jump
            chip8->stack[chip8->sp] = chip8->pc; 
            chip8->sp++;
            chip8->pc = NNN;
            break;
        // Case 0x3000 - 3XNN - Skip if equal
        case 0x3000:
            if (chip8->V[X] == NN) {
                chip8->pc += 2;
            }
            break;
        // Case 0x4000 - 4XNN - Skip if not equal
        case 0x4000:
            if (chip8->V[X] != NN) {
                chip8->pc += 2;
            }
            break;
        // Case 0x5000 - 5XY0 - Skip if registers equal
        case 0x5000:
            if (chip8->V[X] == chip8->V[Y]) {
                chip8->pc += 2;
            }
            break;
        // Case 0x6000 - 6XNN - Set register
        case 0x6000:
            chip8->V[X] = NN;
            break;
        // Case 0x7000 - 7XNN - Add to register
        case 0x7000:
            chip8->V[X] += NN;
            break;
        // Case 0x8000 - 8XYN - 9x maths instructions
        case 0x8000:
            switch(N) {
                case 0x0: chip8->V[X] = chip8->V[Y]; break;
                case 0x1: chip8->V[X] |= chip8->V[Y]; break; // Bitwise OR
                case 0x2: chip8->V[X] &= chip8->V[Y]; break; // Bitwise AND
                case 0x3: chip8->V[X] ^= chip8->V[Y]; break; // Bitwise XOR
                case 0x4: { // Add with carry flag (V[0xF])
                    uint16_t sum = chip8->V[X] + chip8->V[Y];
                    chip8->V[0xF] = (sum > 255) ? 1 : 0;
                    chip8->V[X] = sum & 0xFF;
                    break;
                }
                case 0x5: // Subtract V[Y] from V[X] (V[0xF] = 1 if NO borrow)
                    chip8->V[0xF] = (chip8->V[X] >= chip8->V[Y]) ? 1 : 0;
                    chip8->V[X] -= chip8->V[Y];
                    break;
                case 0x6: // Shift right by 1 (save dropped bit in V[0xF])
                    chip8->V[0xF] = chip8->V[X] & 0x1;
                    chip8->V[X] >>= 1;
                    break;
                case 0x7: // Set V[X] = V[Y] - V[X] (V[0xF] = 1 if NO borrow)
                    chip8->V[0xF] = (chip8->V[Y] >= chip8->V[X]) ? 1 : 0;
                    chip8->V[X] = chip8->V[Y] - chip8->V[X];
                    break;
                case 0xE: // Shift left by 1 (save dropped top bit in V[0xF])
                    chip8->V[0xF] = (chip8->V[X] & 0x80) >> 7;
                    chip8->V[X] <<= 1;
                    break;
            }
            break;
        // Case 0x9000 - 9XY0 - Skip if registers not equal
        case 0x9000:
            if (chip8->V[X] != chip8->V[Y]) {
                chip8->pc += 2;
            }
            break;
        // Case 0xA000 - ANNN - Set index I
        case 0xA000:
            chip8->I = NNN;
            break;
        // Case 0xB000 - BNNN - Jump w/ offset
        case 0xB000:
            chip8->pc = NNN + chip8->V[0];
            break;
        // Case 0xC000 - CXNN - Randint
        case 0xC000:
            chip8->V[X] = (rand() % 256) & NN;
            break;
        // Case 0xD000 - DXYN - Draw sprite
        case 0xD000: {
            // set x,y pos w/ modulo
            uint8_t x_pos = chip8->V[X] % 64;
            uint8_t y_pos = chip8->V[Y] % 32;
            // reset collision flag
            chip8->V[0xF] =  0;
            // loop through each vert row of sprite heaight = N
            for (int row = 0; row < N; row ++) {
                uint8_t sprite_byte = chip8->memory[chip8->I + row];
                if (y_pos + row >= 32) break;
                // loop through each hoz row of sprite
                for (int col = 0; col < 8; col++) {
                    if (x_pos + col >= 64) break;
                    uint8_t sprite_pixel = sprite_byte & (0x80 >> col);
                    if (sprite_pixel != 0) {
                        int idx = (y_pos + row) * 64 + (x_pos + col);
                        // Colission check
                        if (chip8->gfx[idx] == 1) chip8->V[0xF] = 1;
                        // XOR pixel to screen
                        chip8->gfx[idx] ^= 1;
                    }
                }
            }
            break;
        }
        // Case 0xE000 - EXNN - Keypad checks
        // Case 0xE000 - EXNN - Keypad checks
        case 0xE000:
            switch(NN) {
                // 0xE09E - EX9E - Skip if key pressed
                case 0x9E:
                    if (chip8->keypad[chip8->V[X] & 0x0F] != 0) {
                        chip8->pc += 2;
                    }
                    break;
                // 0xE0A1 - EXA1 - Skip if key not pressed
                case 0xA1:
                    if (chip8->keypad[chip8->V[X] & 0x0F] == 0) {
                        chip8->pc += 2;
                    }
                    break;
            }
            break;

        // Case 0xF000 - FXNN - Timers, Fonts, Memory
        case 0xF000:
            switch(NN) {
                // 0xF007 - FX07 - Set delay timer v[x] = dt
                case 0x07: chip8->V[X] = chip8->delay_timer; break;
            // 0xF00A - FX0A - Wait for keypress & release, then store key index in V[X]
            case 0x0A: {
                static int waiting_key = -1;
                if (waiting_key == -1) {
                    for (int i = 0; i < 16; i++) {
                        if (chip8->keypad[i] != 0) {
                            waiting_key = i;
                            break;
                        }
                    }
                    chip8->pc -= 2; // Keep waiting until a key is pressed
                } else {
                    if (chip8->keypad[waiting_key] == 0) {
                        chip8->V[X] = waiting_key;
                        waiting_key = -1; // Released! Advance to next instruction
                    } else {
                        chip8->pc -= 2; // Still holding key down, keep waiting
                    }
                }
                break;
            }

                // 0xF015 - FX15 - Set delay timer dt = v[x]
                case 0x15: chip8->delay_timer = chip8->V[X]; break;
                // 0xF018 - FX18 - Set sound timer st = v[x]
                case 0x18: chip8->sound_timer = chip8->V[X]; break;
                // 0xF01E - FX1E - Add v[x] to index
                case 0x1E: chip8->I += chip8->V[X]; break;
                // 0xF029 - FX29 - Point index to font sprite for v[x]
                case 0x29: chip8->I = chip8->V[X] * 5; break;
                // 0xF033 - FX33 - Binary-Coded decimals
                case 0x33:
                    chip8->memory[chip8->I] = chip8->V[X] / 100;
                    chip8->memory[chip8->I + 1] = (chip8->V[X] / 10) % 10;
                    chip8->memory[chip8->I + 2] = chip8->V[X] % 10;
                    break;
                // 0xF055 - FX55 - Register dump
                case 0x55:
                    for (int i = 0; i <= X; i++) {
                        chip8->memory[chip8->I + i] = chip8->V[i];
                    }
                    break;
                // 0xF065 - FX65 - Load registers
                case 0x65:
                    for (int i = 0; i <= X; i++) {
                        chip8->V[i] = chip8->memory[chip8->I + i];
                    }
                    break;
            }
    }
}


