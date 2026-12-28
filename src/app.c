#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "app.h"
#include "allocator.h"

void initSDL(AppState* state){
    if(SDL_Init(SDL_INIT_VIDEO) < 0){
        printf("Error initializing SDL: %s\n", SDL_GetError());
        exit(1);
    }
    if((state->window = SDL_CreateWindow("Memory Allocator", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0)) == NULL){
        printf("Error creating window: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }
    
    if((state->renderer = SDL_CreateRenderer(state->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)) == NULL){
        printf("Error creating renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(state->window);
        SDL_Quit();
        exit(1);
    }
    alloc_init(&state->allocator);


    state->running = 1;
}


void cleanupSDL(AppState* state){
    SDL_DestroyRenderer(state->renderer);
    SDL_DestroyWindow(state->window);
    SDL_Quit();
}



static void doInput(AppState* state){
    SDL_Event event;
    
    while(SDL_PollEvent(&event)){
        switch (event.type) {
            case SDL_QUIT:
                state->running=0;
                break;
            
            case SDL_MOUSEBUTTONDOWN:
                if(event.button.button == SDL_BUTTON_LEFT){
                    int mx = event.button.x;
                    int my = event.button.y;
                    if(my > BAR_Y + BAR_H || my < BAR_Y) break;
                    for(BlockHeader *b = state->allocator.head; b != NULL; b=b->next){
                        size_t offset = (size_t)((uint8_t*)b - state->allocator.heap);

                        int hdr_x = BAR_X + (int)(((double)offset / HEAP_SIZE ) * BAR_W);
                        int hdr_w = (int)(((double)sizeof(BlockHeader) / HEAP_SIZE) * BAR_W);

                        int pay_w = (int)(((double)b->size / HEAP_SIZE) * BAR_W);

                        if(mx >= hdr_x && mx <= hdr_x + hdr_w + pay_w && !b->is_free){
                            my_free(&state->allocator, (void*)(b+1));
                            puts(state->allocator.last_event);
                            break;
                        }
                    }
                    break;
                }
                break;

            case SDL_KEYDOWN:{
                switch (event.key.keysym.sym) {
                    case SDLK_1:
                        my_malloc(&state->allocator, 16);
                        puts(state->allocator.last_event);
                        break;
                    case SDLK_2:
                        my_malloc(&state->allocator, 32);
                        puts(state->allocator.last_event);
                        break;
                    case SDLK_3:
                        my_malloc(&state->allocator, 64);
                        puts(state->allocator.last_event);
                        break;
                    case SDLK_4:
                        my_malloc(&state->allocator, 128);
                        puts(state->allocator.last_event);
                        break;
                    case SDLK_5:
                        my_malloc(&state->allocator, 256);
                        puts(state->allocator.last_event);
                        break;
                    case SDLK_TAB:
                        switch_strategy(&state->allocator);
                        break;
                    case SDLK_r:
                        alloc_init(&state->allocator);
                        break;
                    default:
                        break;
                }
            }
            default:
                break;
            
        }
    }
}


void frameStep(void* arg){
    AppState* state = arg;
    doInput(state);

    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
    SDL_RenderClear(state->renderer);

    for(BlockHeader *b = state->allocator.head; b != NULL; b=b->next){
        size_t offset = (size_t)((uint8_t*)b - state->allocator.heap);

        int hdr_x = BAR_X + (int)(((double)offset / HEAP_SIZE ) * BAR_W);
        int hdr_w = (int)(((double)sizeof(BlockHeader) / HEAP_SIZE) * BAR_W);

        int pay_x = hdr_x + hdr_w;
        int pay_w = (int)(((double)b->size / HEAP_SIZE) * BAR_W);

        SDL_Rect hdr_rect = {hdr_x, BAR_Y, hdr_w, BAR_H};
        SDL_Rect pay_rect = {pay_x, BAR_Y, pay_w, BAR_H};

        // Draw header (slate gray)
        SDL_SetRenderDrawColor(state->renderer, 72, 79, 88, 255);
        SDL_RenderFillRect(state->renderer, &hdr_rect);

        // Draw payload (dark charcoal if free, blue if allocated)
        if (b->is_free) {
            SDL_SetRenderDrawColor(state->renderer, 33, 38, 45, 255);
        } else {
            SDL_SetRenderDrawColor(state->renderer, 56, 139, 253, 255);
        }
        SDL_RenderFillRect(state->renderer, &pay_rect);

        // borders between blocks
        SDL_SetRenderDrawColor(state->renderer, 13, 17, 23, 255);

        SDL_RenderDrawRect(state->renderer, &hdr_rect);
        SDL_RenderDrawRect(state->renderer, &pay_rect);

    }

    SDL_RenderPresent(state->renderer);
}
