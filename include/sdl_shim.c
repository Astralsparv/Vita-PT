#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <string.h>
#include <stdlib.h>

#include <vita2d.h>

#include "sdl_shim.h"

// internal state

static vita2d_texture *framebuffer_tex=NULL;
static uint32_t start_time = 0;
static SceCtrlData pad;

// keyboard state
static uint8_t key_state[256];

// renderer

void SDL_VitaInitRenderer(int w, int h)
{
    framebuffer_tex = vita2d_create_empty_texture_format(
        w,
        h,
        SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR
    );
}

void SDL_VitaShutdownRenderer(void)
{
    if (framebuffer_tex)
    {
        vita2d_free_texture(framebuffer_tex);
        framebuffer_tex = NULL;
    }
}

// init/time

int SDL_Init(uint32_t flags)
{
    (void)flags;

    start_time = sceKernelGetProcessTimeWide() / 1000;
    memset(key_state, 0, sizeof(key_state));

    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);

    return 0;
}

void SDL_Quit(void)
{
}

uint32_t SDL_GetTicks(void) // ms
{
    uint64_t t = sceKernelGetProcessTimeWide() / 1000;
    return (uint32_t)(t - start_time);
}

void SDL_Delay(uint32_t ms)
{
    sceKernelDelayThread(ms * 1000);
}

// fake window/surface

SDL_Window* SDL_CreateWindow(const char* title, int x, int y, int w, int h, uint32_t flags)
{
    SDL_Window* win = malloc(sizeof(SDL_Window));

    win->w = w;
    win->h = h;
    win->pixels = malloc(w * h * 4);
    memset(win->pixels, 0, w * h * 4);

    SDL_VitaInitRenderer(w, h);

    return win;
}

SDL_Surface* SDL_GetWindowSurface(SDL_Window* window)
{
    SDL_Surface* s = (SDL_Surface*)malloc(sizeof(SDL_Surface));
    s->w = window->w;
    s->h = window->h;
    s->pixels = window->pixels;

    return s;
}

int SDL_UpdateWindowSurface(SDL_Window* window)
{
    if (!framebuffer_tex || !window || !window->pixels)
        return 0;

    void* text_data = NULL;

    vita2d_texture_get_datap(framebuffer_tex);

    if (!text_data)
        return 0;

    memcpy(
        text_data,
        window->pixels,
        window->w * window->h * 4
    );

    vita2d_start_drawing();
    vita2d_clear_screen();

    vita2d_draw_texture(framebuffer_tex, 0, 0);

    vita2d_end_drawing();
    vita2d_swap_buffers();

    sceDisplayWaitVblankStart();

    return 0;
}

// input

static void update_input(void)
{
    sceCtrlPeekBufferPositive(0,&pad,1);
}

int SDL_PollEvent(SDL_Event* event)
{
    update_input();

    if (pad.buttons & SCE_CTRL_START)
    {
        event->type = 1;
        return 1;
    }

    return 0;
}

int SDL_GetKeyboardState(const uint8_t** state)
{
    // do nada! [SELECT] opens on screen keyboard in future?
    // allow bluetooth keyboard? i heard vita can use them natively
    *state = key_state;
    return 0;
}

// wasm3 wrapper

const void* wrap_SDL_Init(IM3Runtime runtime, IM3ImportContext ctx, uint64_t* sp, void* mem)
{
    int flags = (int)sp[0];
    sp[0] = SDL_Init(flags);
    return NULL;
}

const void* wrap_SDL_GetTicks(IM3Runtime runtime, IM3ImportContext ctx, uint64_t* sp, void* mem)
{
    sp[0] = SDL_GetTicks();
    return NULL;
}