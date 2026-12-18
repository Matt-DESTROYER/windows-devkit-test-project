#ifndef TEXTURE_H
#define TEXTURE_H

#include <SDL3/SDL.h>

SDL_Texture* texture_load_png(SDL_Renderer* renderer, const char* path);

#endif
