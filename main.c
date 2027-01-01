#include <stdio.h>
#include <stdbool.h>
#include <SDL.h>

#include "system.h"
#include "renderer.h"
#include "events.h"

int main(int argc, char* argv[])
{
    SDL_Window *window = NULL;  //SDL_Window is the data type and windows is the name of the pointer
    //Null represents the absence of data. 
    SDL_Renderer *renderer = NULL;

    // Initialise system
    if (!SystemInit(&window, &renderer)) { //creates the value and stores info in the original variables which are window and renderer
        return 1;
    }

    const char *battery_files[] = {
        "assets/battery/charging.webp",
        "assets/battery/100p.webp",
        "assets/battery/75p.webp",
        "assets/battery/50p.webp",
        "assets/battery/10p2.webp",
        "assets/battery/10p1.webp",
    };

    const char *home_files[] ={
        "assets/home_menu/background.webp"
    };

    SDL_Texture *battery[6];
    SDL_Texture *home[1];

    for(int i = 0; i < 5; i++){
        battery[i] = IMG_LoadTexture(renderer, battery_files[i]);
    };

    for(int i = 0; i < 1; i++){
        home[i] = IMG_LoadTexture(renderer, home_files[i]);
    };

    if (battery[4] == NULL) {
        printf("Battery loading error: %s\n", IMG_GetError());
    };

    if (home[0] == NULL) {
        printf("Home loading error: %s\n", IMG_GetError());
    };


    SDL_Rect stat_bar = {443, 4, 30, 16};

    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//


    bool running = true;
    SDL_Event event;
    while (running)
    {
        Uint32 frame_start = SDL_GetTicks();

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        RenderScreen(renderer, battery, stat_bar, home);

        Uint32 frame_time = SDL_GetTicks() - frame_start;

        if (frame_time < 33) {
            SDL_Delay(33 - frame_time);
        }
    }
    

    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//
    //---------------------------------------------------------------//

    for(int i = 0; i<5; i++){
        SDL_DestroyTexture(battery[i]);
    }
    SystemCleanup(window, renderer);

    return 0;
}