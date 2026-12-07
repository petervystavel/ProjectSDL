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

	std::vector<Drawable*> drawables;
	
	

	bool running = true;
	bool keyPressed = false;
	bool rectPressed = false;
	bool circlePressed = false;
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

				if (event.key.key == SDLK_A)
				{
					if (event.key.repeat == false)
					{
						SDL_Log("La touche A vient d'etre pressee");
						keyPressed = true;
					}

				}

				if (event.key.key == SDLK_R)
				{
					rectPressed = true;
				}

				if (event.key.key == SDLK_C)
				{
					circlePressed = true;
				}
			}

			

			if (event.type == SDL_EVENT_KEY_UP)
			{
				if (event.key.key == SDLK_A)
				{
					SDL_Log("La touche A vient d'etre relachee");
					keyPressed = false;
				}


				if (event.key.key == SDLK_R)
				{
					rectPressed = false;
				}

			}

			if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
			{
				if (event.button.button == SDL_BUTTON_LEFT)
				{
		

					if (rectPressed)
					{
						SDL_Log("Le clique gauche vient d'etre presse");
						Rectangle* rect = new Rectangle({ 50,100}, { 255, 0, 0, 255 });
						Vector2 mousePos;
						mousePos.x = event.button.x;
						mousePos.y = event.button.y;
						rect->SetPosition(mousePos);
						drawables.push_back(rect);
					}

					if (circlePressed)
					{
						SDL_Log("Le clique gauche vient d'etre presse");
						Circle* circle = new Circle(15.f, { 255, 0, 0, 255 });
						Vector2 mousePos;
						mousePos.x = event.button.x;
						mousePos.y = event.button.y;
						circle->SetPosition(mousePos);
						drawables.push_back(circle);
					}
				}
			}

			if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
				if (event.button.button = SDL_BUTTON_LEFT) {
					SDL_Log("Le clique gauche vient d'etre relache");
				}
			}

			
		}


		//Update =====
		//CODE HERE
		if (keyPressed)
		{
			SDL_Log("La touche A est maintenue");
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
