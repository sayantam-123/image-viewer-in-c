#include <stdio.h>
#include <SDL2/SDL.h>

int main() {
	
	SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "1");
	SDL_SetHint(SDL_HINT_VIDEO_X11_FORCE_EGL, "0");

	
	SDL_Init(SDL_INIT_VIDEO);


	
	int width;
	int height;

	FILE *file = fopen("cat.ppm","rb");
	char some[10000];
	fgets(some,100,file);
	fgets(some,100,file);
	fgets(some,100,file);
	sscanf(some,"%d %d",&width,&height);
	fgets(some,100,file);

	printf("width = %d height = %d",width,height);
	fgets(some,100,file);

   	SDL_Window *window = SDL_CreateWindow("Thingmajik",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,width, height,SDL_WINDOW_SHOWN);

   	SDL_Surface *surface = SDL_GetWindowSurface(window);

	Uint8 rgb[3];
	Uint32 color;

	SDL_Rect pixel = (SDL_Rect){0,0,1,1};
	for(int i = 0; i<height;i++){
		
		for(int j = 0; j<width;j++){
			fread(rgb, 1, 3, file);    // read EXACTLY 3 bytes

        		pixel.x = j;
        		pixel.y = i;

        		Uint32 color = SDL_MapRGB(surface->format, rgb[0], rgb[1], rgb[2]);

        		SDL_FillRect(surface, &pixel, color);

		}
	}

	
	SDL_UpdateWindowSurface(window);
	SDL_Delay(3000);


    	SDL_DestroyWindow(window);
    	SDL_Quit();
    	return 0;
}
