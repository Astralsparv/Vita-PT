cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake")
  else()
    message(FATAL_ERROR "VITASDK not set")
  endif()
endif()

project(vita_test)
include("$ENV{VITASDK}/share/vita.cmake")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -Wall")

add_executable(${PROJECT_NAME}
    src/main.c

    include/emscription_shim.c
    include/sdl_shim.c
    include/wasm_loader.c

    wasm3/source/m3_bind.c
    wasm3/source/m3_code.c
    wasm3/source/m3_compile.c
    wasm3/source/m3_core.c
    wasm3/source/m3_env.c
    wasm3/source/m3_exec.c
    wasm3/source/m3_function.c
    wasm3/source/m3_info.c
    wasm3/source/m3_module.c
    wasm3/source/m3_parse.c
)

target_link_libraries(${PROJECT_NAME}
  vita2d
  SceDisplay_stub
  SceGxm_stub
  SceCtrl_stub
  SceAppMgr_stub
  SceCommonDialog_stub
  SceSysmodule_stub
  m
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    wasm3/source
    include
)

vita_create_self(eboot.bin ${PROJECT_NAME} UNSAFE)

vita_create_vpk(VitaPT.vpk SPRVY0000 eboot.bin
  VERSION 01.00
  NAME "Vita PT"
)