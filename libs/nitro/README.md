# libs/nitro/

Nintendo DS SDK code of the game: matched functions and headers.

## Scope

`libs/nitro/` is where code that ships with the NitroSDK lives. It is *not*
game code — decomp'd game functions go under `src/`.

This directory is consumed by `tools/configure.py`: any subdirectory named
`include/` is automatically added to the compiler search path, so headers
placed under `libs/nitro/include/nitro/*.h` can be included as
`<nitro/foo.h>` from anywhere in the tree.

## Contents and origin

- `*.legacy.c`: 97 functions that match, built with mwcc 1.2/sp2p3. 75 are C; 22 are assembly bodies, because C has no
  word for the instruction or the compiler does not produce the original's registers. 51 of the C functions are empty
  in the game; some of those are game code that is only kept here.
- `include/nitro/`: headers, added when code needs them.

| Header | What | Origin |
|---|---|---|
| `types.h` | integer, fixed-point and `BOOL` types | common names |
| `swi.h` | the 18 BIOS calls at the start of ARM9 main | GBATEK |
| `os.h` | `OSTick` | our own code |
| `os_message.h`, `fs_archive.h`, `gx_oam.h` | message queue, archive, sprite attributes | our own code |
| `os_thread.h` | threads, mutexes, their queues | our own code |
| `fx_mtx.h` | matrices | our own code |
| `fx.h` | fixed-point constants and functions | written here after the SDK's public names |

**Origin and licence.** Until December 2026 all 97 functions and the headers `os.h`, `os_thread.h`, `os_printf.h`,
`fx_vec.h` and `fx_mtx.h` were copies from public projects for which we know of no licence. They were removed and
rewritten from the game's machine code and our own matched code, without consulting the old files; `os_printf.h` and
`fx_vec.h` were not needed any more. The names of the functions stayed: they are the SDK's. Take nothing from a project
without a clear licence. For new code and headers use our own matched code and data, with a line of evidence, or a
project with a clear licence (MIT, CC0) and name both.

## Naming

Use the NitroSDK-official module prefixes when you add new files:

| Prefix  | Module                                  |
|---------|-----------------------------------------|
| `OS_*`  | operating system core (interrupts, arenas, threads) |
| `GX_*`  | 2D graphics (BG, OBJ, palette, VRAM banks) |
| `G2_*` / `G3_*` | 2D / 3D graphics submodules      |
| `FX_*`  | fixed-point math                        |
| `MI_*`  | memory / DMA                            |
| `FS_*`  | filesystem                              |
| `CARD_*`| game card / eeprom / backup             |
| `PAD_*` | input                                   |
| `SND_*` | sound                                   |
| `PXI_*` | ARM7 ↔ ARM9 IPC                         |
| `TP_*`  | touch panel                             |
| `RTC_*` | real-time clock                         |
| `WM_*`  | wireless                                |

One header per module: `libs/nitro/include/nitro/os.h`,
`libs/nitro/include/nitro/gx.h`, etc. Implementation files go next to the
header under `libs/nitro/os/`, `libs/nitro/gx/`, etc. — mirror whatever
subdivision the real SDK uses when in doubt.

## References

- Martin Korth's [GBATEK](https://problemkaputt.de/gbatek.htm) documents the hardware and the BIOS calls in `swi.h`.
