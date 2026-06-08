#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include <vita2d.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>

#include "wasm3.h"
#include "m3_env.h"

#include "picotron_wasm.h"
#include "sdl_shim.h"
#include "wasm_loader.h"
#include "emscripten_shim.h"

// log to a file during runtime, avoids a lack of printing to terminal & avoids a crash removing logs

static void log_line(const char *fmt, ...)
{
    FILE *f = fopen("ux0:/vitaPT.log", "a");
    if (!f) return;

    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);

    fprintf(f, "\n");
    fclose(f);
}

// p64 cartridge
// test cartridge with btn() tests and print

const char *p64cart_str = "7036340248040000f6282e696e666f2e706f6400c22d2d5b5b706f642c637265617465643d22323032362d30352d32362032313a31343a3332222c6d6f646966691f00000300f6382031373a34333a3338222c72756e74696d653d32372c73616e64626f783d66616c73652c776f726b7370616365733d7b7b6c6f636174696f6e3d226d61696e2e6c7561233232222400a75f696e6465783d317d2c2b00be6766782f302e67667823312b0050327d7d5d5d22001000050006d6001f46d60031255d5d7c006f00ff22010000550001ff01352d30312d31372031303a33353a3438550007c033383a3030222c7265766973da00f673355d5d6c7a3400c500000042310000f3217b5b305d3d7b626d703d707875004320101004f056071007c017d017c0071007f0562c666c6167733d302c70616e5f780800c7793d302c7a6f6f6d3d387d2c3e00e00e0e04b710b710f70c105c171e170500a0771cb71c771e175c101705006ff70c10b710b75200190090001ff03100ff0100f90ca0ff05070704570067002c070e370c370e072c0067005771001e0f28000f01000620bc508400147dd8014500ff0c033001dc5f666f726d61743d22726177229201051e014f363a343792010847323a33373d019032345d5d0a66756e632502f700205f696e697428290a090a656e640a1800667570646174651a00005702256c202000927062746e286e290a09180024763d10006269662028763dc402e3292072657475726e202230220a090c001c766a004064726177680030636c730700f01b7072696e7428225c5e775c5e745669746174726f6e21222c31362c302c37290a0973707228312c302c309c00042f0066222c302c32343f00f410445041442f4c6566744a6f7922290a09666f7220693d302c203320646f0a0927001020b700f102222e2e692e2e2229222e2e223a20222e2edd00506929290a09ab00042c0036582c5a4a004f342c20354a0026464d656e754b003f362c364a00264a52696768e3004f382c31314f002636412f424a004f31322c312e01277742756d706572734f003f342c3133011f80656e646d61702f0005000fa5043e0055007f302e6d617000b1a10420081f0047373a343464031231a104b15400000044100000f0087b9d04fc0875736572646174612822693136222c333203002f223001270442fba12229a804503d300800d2aa04f00474696c655f683d31360a0060773d31367d7d73bb051f73bb05411173bb055f73667800fd160104ce372d33312030383a33303a3216010c1f0005160112301601a0a00000000b0a0000ff30ad05f268032800000400040f4010020e0001a0012002a00e000f10000df0ca010203400f0f9004050607400c9008090a0b400c900f0c0f0d0f0e0c400cf0ff0100ebff27aa0110060f30100120012001f0000210020e1001200f212001300f40f0c30f280ffff0c60ff80a0fff0f800ff70f0d01f0090110060e307401f002bd1fff0100accfc80f40000f1040ffffb0550080ffea50ffffffff29";

// wasm stuffs

static IM3Environment env;
static IM3Runtime runtime;
static IM3Module module;

//static IM3Function wasm_main = NULL;
//static IM3Function wasm_loop = NULL;

// controller

static SceCtrlData pad;

// initialise WASM

static void init_wasm(void)
{
    M3Result result;

    env = m3_NewEnvironment();
    if (!env)
        return;

    runtime = m3_NewRuntime(env, 64*1024, NULL);
    if (!runtime){
		return;
	}

    result = m3_ParseModule(
        env,
        &module,
        picotron_wasm,
        picotron_wasm_len
    );

    if (result) {
        log_line("Parse failed: %s", result);
    }

    result = m3_LoadModule(runtime, module);

    if (result) {
        log_line("Load failed: %s", result);
    }
	
	log_line("finding _main");
	IM3Function fn;

	M3Result r =
		m3_FindFunction(
			&fn,
			runtime,
			"_main"
		);

	log_line(
		"_main lookup = %s",
		r ? r : "OK"
	);

    m3_FreeRuntime(runtime);
    m3_FreeEnvironment(env);

	log_line("finished");
}

// main loop

int main(void)
{
    vita2d_init();
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);

    FILE *f = fopen("ux0:/vitaPT.log", "w");
    if (f) fclose(f);

    init_wasm();

    while (1)
    {
        sceCtrlPeekBufferPositive(0, &pad, 1);

        if (pad.buttons & SCE_CTRL_START)
            break;

		/*
        if (wasm_loop)
        {
            M3Result r = m3_CallV(wasm_loop);
            if (r)
            {
                log_line("loop error: %s", r);
                wasm_loop = NULL;
            }
        }*/

        // bg
		// future: make red for fail, green for success (until setup an actual display, way later)
		// makes a teeny bit faster to know whether something worked or not instead of reading through logs
		
        vita2d_start_drawing();
        vita2d_clear_screen();
        vita2d_draw_rectangle(0, 0, 960, 544, RGBA8(0, 0, 80, 255));
        vita2d_end_drawing();
        vita2d_swap_buffers();

        sceDisplayWaitVblankStart();
    }

    vita2d_fini();

    return 0;
}