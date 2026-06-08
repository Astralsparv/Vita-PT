# Picotron Vita Emulator

## Warning

This is *not* finished and is shared so others can help or view the status of the project.

This project is not associated with Lexaloffle.

This is based upon webexports from Picotron and **not** the source code or the binary packages for paid versions of Picotron - piracy from Lexaloffle is **not** supported here.

## Overview

This is an emulator for Picotron, intended for use on the Playstation Vita, packaged in a .vpk format.

## Capabilities (theoretical)

The theoretical capabilities of this would be the same capabilities that a web export has in Picotron.

With using Picotron's webexport WASM (acquired from the .html export), the full capabilities of Picotron would be hopefully be able to be achieved.

This would likely require a vita-side cartridge switcher to be able to switch between different cartridges (cartridges being the `p64cart_str` variable found in .html exports).

## How does this work?

Using [picotron.wasm](picotron.wasm), this is converted into a C header ([picotron_wasm.h](include/picotron_wasm.h)) and would allow for the wasm to be run by [WASM3](https://github.com/wasm3/wasm3/blob/main/README.md).

## Miscellaneous files

### wasm dumps

[outputwasmobjdump.txt](outputwasmobjdump.txt)

[picotron_objdump.txt](picotron_objdump.txt)

[wasm_clean.txt](wasm_clean.txt)

[wasm_only.txt](wasm_only.txt)

[wasm.txt](wasm.txt)

### other

[tut.txt](tut.txt) - personal reminders for stuff in this

[vita.html](vita.html) - the web export of a test cart; this has some issues from me messing around with the internals, but has some code expanded instead of being all in one massive line.

[picotron.wasm](picotron.wasm) - the wasm extracted from the webexport

[build.sh](build.sh) - a simple script run from the root of this project to build the vpk (vita package)

## Collaboration

Feel free to join in! I'm suffering here and I'd love some help.

The current goal is getting the WASM to be able to run, requiring emscripten to be patched into the Vita until the things that Picotron relies on from emscripten are implemented.

I suggest making use of Vita3K to develop faster - I've been using physical hardware before realising I can use this.

The log that is created with this is found at `%appdata%/Vita3K/Vita3K/ux0/vitaPT.log`.

## Licensing

This project is currently licensed under the [MIT license](LICENSE).

[WASM3's license](https://github.com/wasm3/wasm3/blob/main/LICENSE) - MIT License