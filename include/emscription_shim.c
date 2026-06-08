#include <stdint.h>
#include <string.h>

#include "wasm3.h"
#include "emscripten_shim.h"

uint32_t g_main_loop_index = 0;

void emscripten_set_main_loop(
    void (*func)(),
    int fps,
    int simulate_infinite_loop)
{
    (void)func;
    (void)fps;
    (void)simulate_infinite_loop;
}

int emscripten_get_heap_size(void)
{
    return 256 * 1024 * 1024;
}

int emscripten_resize_heap(int size)
{
    (void)size;
    return 1;
}

int emscripten_is_main_browser_thread(void)
{
    return 1;
}

void emscripten_memcpy_big(
    void* dst,
    const void* src,
    int size)
{
    memcpy(dst, src, size);
}

void emscripten_start_fetch(void)
{
}

void emscripten_asm_const_int(void)
{
}

void emscripten_asm_const_ii(void)
{
}

void emscripten_abortOnCannotGrowMemory(void)
{
    // 👉👈 do not abort pretty please with a cherry on top
}

// wasm3 wrappers

const void* wrap_emscripten_set_main_loop(
    IM3Runtime runtime,
    IM3ImportContext ctx,
    uint64_t* sp,
    void* mem)
{
    (void)runtime;
    (void)ctx;
    (void)mem;

    g_main_loop_index = (uint32_t)sp[0];

    return NULL;
}