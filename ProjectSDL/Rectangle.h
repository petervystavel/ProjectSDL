#pragma once

#include "Drawable.h"

class Rectangle : public Drawable
{
public:
	Rectangle(Vector2 size, Color color = { 255,255,255,255 })
		: Drawable(size, color) {};

	void Draw(SDL_Renderer* renderer) override;
};

