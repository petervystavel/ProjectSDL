#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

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

	Circle c1(200);
	c1.SetPosition(center);

	bool running = true;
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
		}


		//Update =====
		//CODE HERE

		//Draw =======

		// 1 Clear
		SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);
		SDL_RenderClear(renderer);

		// 2 CODE HERE

		c1.Draw(renderer);

		// 3 Display all
		SDL_RenderPresent(renderer);
		SDL_Delay(16);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
