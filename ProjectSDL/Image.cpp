#include "Image.h"

Image::Image(SDL_Renderer* renderer, const char* path)
	: Drawable({ -1, -1 }, { 255,255,255,255 })
{
	SDL_Surface* surface = SDL_LoadBMP(path);
	m_texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);
}

void Image::Draw(SDL_Renderer* renderer)
{
	SDL_FRect dst;

	dst.x = m_position.x;
	dst.y = m_position.y;
	dst.w = m_texture->w;
	dst.h = m_texture->h;

	SDL_RenderTexture(renderer, m_texture, NULL, &dst);
}
