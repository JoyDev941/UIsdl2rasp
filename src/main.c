#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdbool.h>


int main(int argc, char* argv[])
{
    // Initialise SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL Initialisation Error: %s\n", SDL_GetError());
        return 1;
    }

    //init image
    // Initialise SDL_image with WebP support
    if (!(IMG_Init(IMG_INIT_WEBP) & IMG_INIT_WEBP)) {
        printf("SDL_image WebP Error: %s\n", IMG_GetError());
    }

    //hide cursor
    SDL_ShowCursor(SDL_DISABLE);

    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "NexPlayer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        480,
        320,
        SDL_WINDOW_SHOWN
    );
    if (window == NULL) {
        printf("Window Creation Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_SOFTWARE
    );

    if (renderer == NULL) {
        printf("Renderer Creation Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    //load image
    SDL_Texture *battery = IMG_LoadTexture(

        renderer,

        "assets/charging.webp"

    );

    if (battery == NULL) {
        printf("Battery loading error: %s\n", IMG_GetError());
    }

    SDL_Rect battery_rect = {443, 3, 30, 18};

    if (renderer == NULL) {
        printf("Renderer Creation Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    // Main application loop
    bool running = true;
    SDL_Event event;
    while (running)
    {
        // Handle events
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        //RENDER START

        SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
        SDL_RenderClear(renderer);

        SDL_Rect top_bar = {
            0,  //X
            0,  //Y
            480,    //width
            24  //height
        };

        SDL_SetRenderDrawColor(renderer, 32, 35, 43, 255);
        SDL_RenderFillRect(renderer, &top_bar);

        // Display battery icon
        SDL_RenderCopy(renderer, battery, NULL, &battery_rect);

        // Display rendered frame
        SDL_RenderPresent(renderer);
    }
    // Clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_DestroyTexture(battery);

    IMG_Quit();
    SDL_Quit();
    return 0;
}