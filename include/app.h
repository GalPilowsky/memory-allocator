#ifndef APP_H
#define APP_H

#include <SDL.h>
#include "allocator.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define BAR_X 60
#define BAR_Y 120

#define BAR_W 1160
#define BAR_H 140

typedef struct{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int running;
    Allocator allocator;

} AppState;

void initSDL(AppState* state);
void cleanupSDL(AppState* state);
void frameStep(void* arg);

#endif