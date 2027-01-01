#include "system.h"
#include <stdio.h>

bool SystemInit(SDL_Window **window, SDL_Renderer **renderer)
{
    // Initialise SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL Initialisation Error: %s\n", SDL_GetError());
        return false;
    }

    // Initialise SDL_image
    if (!(IMG_Init(IMG_INIT_WEBP) & IMG_INIT_WEBP)) {
        printf("SDL_image WebP Error: %s\n", IMG_GetError());
        SDL_Quit();
        return false;
    }

    // Hide cursor
    SDL_ShowCursor(SDL_DISABLE);

    // Create window
    *window = SDL_CreateWindow(
        "NexPlayer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        480,
        320,
        SDL_WINDOW_SHOWN
    );

    if (*window == NULL) {
        printf("Window Creation Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    // Create renderer
    *renderer = SDL_CreateRenderer(
        *window,
        -1,
        SDL_RENDERER_SOFTWARE
    );

    if (*renderer == NULL) {
        printf("Renderer Creation Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(*window);
        *window = NULL;
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    return true;
}

void SystemCleanup(SDL_Window *window, SDL_Renderer *renderer)
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();
}