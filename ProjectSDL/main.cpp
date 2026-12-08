#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <iostream>

#include "Rectangle.h"
#include "Circle.h"

#define WIDTH 800
#define HEIGHT 600

#define FPS 60
#define TARGET_ELAPSED_NS 1000000000 / FPS

int Rand(int min, int max) 
{
	return min + (rand() % (max - min));
}

int main(int argc, char* argv[])
{
	srand(time(NULL));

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
	
	Circle* c = new Circle(Rand(10, 20));
	c->SetPosition( center );
	drawables.push_back(c);
	

	//for (int i = 0; i < 1000; i++) 
	//{
	//	Circle* c = new Circle(Rand(10, 20));
	//	c->SetPosition({ Rand(0, WIDTH), Rand(0, HEIGHT) });
	//	drawables.push_back(c);
	//}
	int fps = 0;

	bool running = true;
	
	float deltaTime = 0;

	while (running)
	{
		float start = SDL_GetTicksNS();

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
		c->Move({ 500.f * deltaTime, 0.f });

		Vector2 pos = c->GetPosition({ 0,0 });
		if (pos.x > WIDTH)
			c->SetPosition({ 0.f, pos.y }, { 1,0 });

		//Draw =======

		// 1 Clear
		SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);
		SDL_RenderClear(renderer);

		// 2 CODE HERE
		for (int i = 0; i < drawables.size(); i++) 
		{
			drawables[i]->Draw(renderer);
		}

		// 3 Display all
		SDL_RenderPresent(renderer);
		
		float elapsedNS = SDL_GetTicksNS() - start;
		float remainsNS = TARGET_ELAPSED_NS - elapsedNS;

		float remainsMS = remainsNS / 1000000;

		if (remainsMS > 0) 
		{
			SDL_Delay(remainsMS);
			elapsedNS = TARGET_ELAPSED_NS;
		}

		deltaTime = elapsedNS / 1000000000;

		float currentFPS = 1000000000 / elapsedNS;
		std::cout << currentFPS << std::endl;
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	
	for (int i = 0; i < drawables.size(); i++) 
	{
		delete drawables[i];
	}

	return 0;
}
