#include "renderer.h"

void RenderScreen(SDL_Renderer *renderer, SDL_Texture *battery[], SDL_Rect battery_rect, SDL_Texture *home[])
{

    //background canva color
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_RenderClear(renderer);

    //establish background
    SDL_Rect background_rect = {0, 24, 960, 294};
    SDL_RenderCopy(renderer, home[0], NULL, &background_rect);

    //Stats bar time, plusbatter
    SDL_Rect top_bar = {0, 0, 480, 24}; //x, y, width, height
    SDL_SetRenderDrawColor(renderer, 32, 35, 43, 255);
    SDL_RenderFillRect(renderer, &top_bar);

    //load
    SDL_RenderCopy(renderer, battery[1], NULL, &battery_rect);

    SDL_RenderPresent(renderer);
}