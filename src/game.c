#include "game.h"
#include "texture.h"
#include "player.h"
#include "error.h"

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <stdio.h>

#include <stdint.h>

int game_run(void) {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		error("SDL initialization failed: %s\n", SDL_GetError());
		return EXIT_FAILURE;
	}

	SDL_Window *window = SDL_CreateWindow(
		"Arcade Game",
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		0
	);

	if (!window) {
		error("Window creation failed: %s\n", SDL_GetError());
		SDL_Quit();
		return EXIT_FAILURE;
	}

	SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

	if (!renderer) {
		error("Renderer creation failed: %s\n", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return EXIT_FAILURE;
	}

	SDL_Texture* player_texture = texture_load_png(renderer, "assets/images/roguelike/roguelikeChar_transparent.png");
	if (!player_texture) {
		error("Could not load test texture\n");
	}

	Player player;
	player_init(&player);

	bool running = true;

	int previous_time = SDL_GetPerformanceCounter();
	double frequency = (double)SDL_GetPerformanceFrequency();

	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT)
				running = false;
		}

		int current_time = SDL_GetPerformanceCounter();
		float delta_time = (float)(
			(double)(current_time - previous_time) / frequency
		);

		previous_time = current_time;

		// avoid enormous updates after pauses or debugger stops
		if (delta_time > 0.05f)
			delta_time = 0.05f;

		player_update(&player, delta_time);

		SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
		SDL_RenderClear(renderer);

		player_render(renderer, player_texture, &player);

		SDL_RenderPresent(renderer);
	}

	SDL_DestroyTexture(player_texture);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return EXIT_SUCCESS;
}
