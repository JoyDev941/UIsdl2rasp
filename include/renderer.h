#ifndef RENDERER_H
#define RENDERER_H

#include <SDL.h>

void RenderScreen(SDL_Renderer *renderer, SDL_Texture *battery[], SDL_Rect stat_bar, SDL_Texture *home[]);

#endif