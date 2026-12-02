#include "Rectangle.h"

void Rectangle::Draw(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, m_color.r, m_color.g, m_color.b, m_color.a);

	SDL_FRect rect;

	rect.x = m_position.x;
	rect.y = m_position.y;
	rect.w = m_size.x;
	rect.h = m_size.y;

	SDL_RenderRect(renderer, &rect);
}
