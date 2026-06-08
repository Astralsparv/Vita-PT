#ifndef EMSCRIPTEN_SHIM_H
#define EMSCRIPTEN_SHIM_H

#include <stdint.h>
#include "wasm3.h"

extern uint32_t g_main_loop_index;

int emscripten_get_heap_size(void);
int emscripten_resize_heap(int size);
int emscripten_is_main_browser_thread(void);

void emscripten_start_fetch(void);
void emscripten_asm_const_int(void);
void emscripten_asm_const_ii(void);
void emscripten_abortOnCannotGrowMemory(void);

const void* wrap_emscripten_set_main_loop(
    IM3Runtime runtime,
    IM3ImportContext ctx,
    uint64_t* sp,
    void* mem
);

#endif