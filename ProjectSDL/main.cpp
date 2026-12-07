#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>

#include "Rectangle.h"
#include "Circle.h"

#define WIDTH 800
#define HEIGHT 600

int main(int argc, char* argv[])
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("Initialisation impossible : %s", SDL_GetError());
		return 1;
	}

	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;

	if (!SDL_CreateWindowAndRenderer("SDL", WIDTH, HEIGHT, 0, &window, &renderer))
	{
		SDL_Log("Creation impossible : %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	Vector2 center = { WIDTH / 2, HEIGHT / 2 };

	Circle* player = new Circle(20);
	Circle* circle = new Circle(20, { 255,0,0,255 });
	circle->SetPosition(center);

	std::vector<Drawable*> drawables;
	drawables.push_back(player);
	drawables.push_back(circle);
	bool running = true;

	Vector2 move = { 0,0 };

	Color c1 = { 255, 0, 0, 255 };
	Color c2 = { 0, 255, 0,255 };

	while (running)
	{
		//Event ======
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				running = false;
			}

			if (event.type == SDL_EVENT_KEY_DOWN) {
				if (event.key.key == SDLK_ESCAPE) {
					running = false;
				}

				if (event.key.repeat == false)
				{
					if (event.key.key == SDLK_Z)
					{
						move.y -= 10;
					}

					if (event.key.key == SDLK_Q)
					{
						move.x -= 10;
					}

					if (event.key.key == SDLK_S)
					{
						move.y += 10;
					}

					if (event.key.key == SDLK_D)
					{
						move.x += 10;
					}
				}
			}

			if (event.type == SDL_EVENT_KEY_UP)
			{
				if (event.key.key == SDLK_Z)
				{
					move.y += 10;
				}

				if (event.key.key == SDLK_Q)
				{
					move.x += 10;
				}

				if (event.key.key == SDLK_S)
				{
					move.y -= 10;
				}

				if (event.key.key == SDLK_D)
				{
					move.x -= 10;
				}
			}
		}

		//Update =====
		circle->Move({ 0, 5 });
		Vector2 position = circle->GetPosition({ 0, 0 });
		if (position.y > HEIGHT)
		{
			circle->SetPosition({ position.x, 0 }, { 0, 1 });
		}

		player->Move(move);

		if (Intersects(circle, player))
		{
			circle->SetColor(c2);
			player->SetColor(c2);
		}
		else 
		{
			circle->SetColor(c1);
			player->SetColor(c1);
		}
		//Draw =======

		// 1 Clear
		SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);
		SDL_RenderClear(renderer);

		// 2 CODE HERE

		for (int i = 0; i < drawables.size(); i++) {
			drawables[i]->Draw(renderer);
		}

		// 3 Display all
		SDL_RenderPresent(renderer);
		SDL_Delay(16);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	for (int i = 0; i < drawables.size(); i++) {
		delete drawables[i];
	}

	return 0;
}
