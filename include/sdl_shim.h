#ifndef SDL_SHIM_H
#define SDL_SHIM_H

#include <stdint.h>
#include <psp2/ctrl.h>

#ifdef __cplusplus
extern "C" {
#endif

// init & ticks

int SDL_Init(uint32_t flags);
void SDL_Quit(void);

uint32_t SDL_GetTicks(void);
void SDL_Delay(uint32_t ms);

// surface/window

typedef struct SDL_Window {
    int w;
    int h;
    void* pixels;
} SDL_Window;

typedef struct SDL_Surface {
    int w;
    int h;
    void* pixels;
} SDL_Surface;

SDL_Window* SDL_CreateWindow(const char* title, int x, int y, int w, int h, uint32_t flags);
SDL_Surface* SDL_GetWindowSurface(SDL_Window* window);
int SDL_UpdateWindowSurface(SDL_Window* window);

// input

typedef struct SDL_Event {
    int type;
} SDL_Event;

int SDL_PollEvent(SDL_Event* event);

int SDL_GetKeyboardState(const uint8_t** state);

// wasm3 wrappers

#include "wasm3.h"

const void* wrap_SDL_Init(IM3Runtime runtime, IM3ImportContext ctx, uint64_t* sp, void* mem);
const void* wrap_SDL_GetTicks(IM3Runtime runtime, IM3ImportContext ctx, uint64_t* sp, void* mem);

#ifdef __cplusplus
}
#endif

#endif