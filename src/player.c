#include "player.h"

#include <SDL3/SDL.h>

void player_init(Player* player) {
	player->x = 400.0f;
	player->y = 300.0f;
	player->width = 32.0f;
	player->height = 32.0f;
	player->speed = 250.0f;
}

void player_update(Player* player, float delta_time) {
	const bool* keyboard = SDL_GetKeyboardState(NULL);

	float dx = 0.0f;
	float dy = 0.0f;

	if (keyboard[SDL_SCANCODE_W] || keyboard[SDL_SCANCODE_UP])
		dy -= 1.0f;
	if (keyboard[SDL_SCANCODE_S] || keyboard[SDL_SCANCODE_DOWN])
		dy += 1.0f;
	if (keyboard[SDL_SCANCODE_A] || keyboard[SDL_SCANCODE_LEFT])
		dx -= 1.0f;
	if (keyboard[SDL_SCANCODE_D] || keyboard[SDL_SCANCODE_RIGHT])
		dx += 1.0f;

	if (dx != 0.0f && dy != 0.0f) {
		dx *= 0.70710678f;
		dy *= 0.70710678f;
	}

	player->x += dx * player->speed * delta_time;
	player->y += dy * player->speed * delta_time;

	if (player->x < 0.0f)
		player->x = 0.0f;

	if (player->y < 0.0f)
		player->y = 0.0f;

	if (player->x > 800.0f)
		player->x = 800.0f - player->width;

	if (player->y > 600.0f)
		player->y = 600.0f - player->height;
}

void player_render(SDL_Renderer* renderer, SDL_Texture* texture, const Player* player) {
	SDL_FRect source = {
		0.0f, 0.0f,
		16.0f, 16.0f
	};

	SDL_FRect destination = {
		player->x,
		player->y,
		player->width,
		player->height
	};

	SDL_RenderTexture(renderer, texture, &source, &destination);
}
