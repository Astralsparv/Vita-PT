#include "wasm3.h"
#include "m3_env.h"
#include "sdl_shim.h"

extern IM3Environment env;
extern IM3Runtime runtime;

void link_sdl(IM3Module module)
{
    m3_LinkRawFunction(module, "env", "_SDL_Init", "i(i)", wrap_SDL_Init);

    m3_LinkRawFunction(module, "env", "_SDL_GetTicks", "i()", wrap_SDL_GetTicks);
}