#ifndef SYSTEM_H
#define SYSTEM_H

#include <SDL.h>
#include <SDL_image.h>
#include <stdbool.h>

bool SystemInit(SDL_Window **window, SDL_Renderer **renderer);

void SystemCleanup(SDL_Window *window, SDL_Renderer *renderer);

#endif