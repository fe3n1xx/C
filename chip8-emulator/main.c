#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "c8em.h"

// Main loop
int main(int argc, char *argv[]) {
    // Check for runtime arg (.ch8 rom path)
    if (argc < 2) {
        printf("Usage: %s <rom.ch8>\n", argv[0]);
        return 1;
    }
    srand(time(NULL));
    // Create chip
    Chip8_t chip8;
    // Initialise chip
    chip8_init(&chip8);
    // Load the rom
    if (chip8_load_rom(&chip8, argv[1]) != 0) {
        printf("Failed to load ROM: %s\n", argv[1]);
        return 1;
    }
    // Initialise SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL Init failed: %s\n", SDL_GetError());
        return 1;
    }
    // Create SDL Window
    SDL_Window *window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        640,320,
        SDL_WINDOW_SHOWN
    );

    // Render SDL Window
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    SDL_Event event;
    // Game loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = 0;
        }
        
        // Read live keyboard state directly
        const uint8_t *keys = SDL_GetKeyboardState(NULL);
        if (keys[SDL_SCANCODE_ESCAPE]) running = 0;

        chip8.keypad[0x1] = keys[SDL_SCANCODE_1];
        chip8.keypad[0x2] = keys[SDL_SCANCODE_2];
        chip8.keypad[0x3] = keys[SDL_SCANCODE_3];
        chip8.keypad[0xC] = keys[SDL_SCANCODE_4];

        chip8.keypad[0x4] = keys[SDL_SCANCODE_Q];
        chip8.keypad[0x5] = keys[SDL_SCANCODE_W];
        chip8.keypad[0x6] = keys[SDL_SCANCODE_E];
        chip8.keypad[0xD] = keys[SDL_SCANCODE_R];

        chip8.keypad[0x7] = keys[SDL_SCANCODE_A];
        chip8.keypad[0x8] = keys[SDL_SCANCODE_S];
        chip8.keypad[0x9] = keys[SDL_SCANCODE_D];
        chip8.keypad[0xE] = keys[SDL_SCANCODE_F];

        chip8.keypad[0xA] = keys[SDL_SCANCODE_Z];
        chip8.keypad[0x0] = keys[SDL_SCANCODE_X];
        chip8.keypad[0xB] = keys[SDL_SCANCODE_C];
        chip8.keypad[0xF] = keys[SDL_SCANCODE_V];

        int foriter = 0;
        while (foriter <= 9) {
            chip8_cycle(&chip8);
            foriter += 1;
        }

        // Tick down timers at 60Hz
        if (chip8.delay_timer > 0) chip8.delay_timer--;
        if (chip8.sound_timer > 0) chip8.sound_timer--;

        // Clear screen to black
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw white pixels from gfx buffer
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 64; x++) {
                if (chip8.gfx[y * 64 + x] == 1) {
                    SDL_Rect rect = { x * 10, y * 10, 10, 10 };
                    SDL_RenderFillRect(renderer, &rect);
                }
            }
        }

        // Present frame and cap to ~60 FPS
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // Cleanup SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
