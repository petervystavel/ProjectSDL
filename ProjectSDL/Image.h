#pragma once

#include "Drawable.h"

class Image : public Drawable
{
	SDL_Texture* m_texture;

public:
	Image(SDL_Renderer* renderer, const char* path);

	void Draw(SDL_Renderer* renderer) override;
};

