#ifndef PLAYER_H
#define PLAYER_H

#include <SDL3/SDL.h>

typedef struct Player {
	float x;
	float y;
	float width;
	float height;
	float speed;
} Player;

void player_init(Player* player);
void player_update(Player* player, float delta_time);
void player_render(SDL_Renderer* renderer, SDL_Texture* texture, const Player* player);

#endif
