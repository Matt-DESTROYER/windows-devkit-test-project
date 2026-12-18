#include "texture.h"
#include "error.h"

#include <png.h>
#include <stdio.h>
#include <stdlib.h>

SDL_Texture* texture_load_png(SDL_Renderer* renderer, const char* path) {
	png_image image = {0};
	image.version = PNG_IMAGE_VERSION;

	if (!png_image_begin_read_from_file(&image, path)) {
		error("Failed to open PNG '%s': %s\n", path, image.message);
		return NULL;
	}

	image.format = PNG_FORMAT_RGBA;

	png_bytep pixels = malloc(PNG_IMAGE_SIZE(image));

	if (!pixels) {
		error("Failed to allocate memory for PNG '%s'\n", path);
		png_image_free(&image);
		return NULL;
	}

	if (!png_image_finish_read(&image, NULL, pixels, 0, NULL)) {
		error("Failed to decode PNG '%s': %s\n", path, image.message);

		free(pixels);
		png_image_free(&image);
		return NULL;
	}

	SDL_Surface* surface = SDL_CreateSurfaceFrom(
		(int)image.width,
		(int)image.height,
		SDL_PIXELFORMAT_RGBA32,
		pixels,
		(int)(image.width * 4)
	);

	if (!surface) {
		error("Failed to create SDL surface: %s\n", SDL_GetError());

		free(pixels);
		png_image_free(&image);
		return NULL;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	if (!texture) {
		error("Failed to create SDL texture: %s\n", SDL_GetError());
	}

	SDL_DestroySurface(surface);
	free(pixels);
	png_image_free(&image);

	return texture;
}
