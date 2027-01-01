# libs/nitro/

Headers for the Nintendo DS libraries that the game was built with, and some small functions. All
three versions of the game share these files.

Most code of the libraries is not here but in `src/main/`, in files named after their function. The
endings `.legacy.c` and `.legacy_sp3.c` there choose the compiler version
([BUILD.md](../../BUILD.md#toolchain)).

## Headers

`tools/configure.py` adds every `include/` folder under `libs/` to the search path, so the headers are
included as `<nitro/…>` and `<nnsys/…>`. Most of them say in their first line what they cover.

| Subject | Headers in `include/` |
|---|---|
| Types, BIOS calls | `nitro/types.h`, `swi.h` |
| Threads, messages, interrupts, time, caches, text output | `nitro/os.h` and `os_….h`, `std.h` |
| Memory and DMA | `nitro/mi.h`, `mi_dma.h` |
| Fixed-point numbers, matrices, vectors, checksums | `nitro/fx.h`, `fx_div.h`, `fx_mtx.h`, `vec.h`, `math_crc.h` |
| Files | `nitro/fs.h` and `fs_….h` |
| Display, 2D and 3D | `nitro/gx.h`, `gx_load.h`, `gx_oam.h`, `g2.h`, `g3.h` |
| Sound commands, clock, power, the other processor | `nitro/snd.h`, `rtc.h`, `pm.h`, `pxi.h` |
| Wireless and network | `nitro/wm.h`, `wm_state.h`, `wcm.h`, `cps_….h`, `dwc_friend.h` |
| Lists and heaps | `nnsys/fnd.h`, `fnd_heap.h` |
| Sprites, models, texture memory | `nnsys/g2d.h`, `g2d_load.h`, `g3d_ge.h`, `g3d_glb.h`, `gfd.h` |
| Sound archive and players | `nnsys/snd.h`, `snd_arc.h`, `snd_arc_info.h` |

Larger structures of the libraries are in `include/game/`, for example `wireless_library.h` and `cps.h`.
[A tour of the code](../../docs/code-tour.md#what-the-library-prefixes-mean) explains the prefixes.

## Functions

The `.legacy.c` files are built with mwcc 1.2/sp2p3. Some are assembly bodies, because C has no word for
the instruction or the compiler does not produce the original's registers. Many of the others are
empty in the game. Some of them are the game's own code and not the library's: those that start with
`Ov002_`, `Ov003_`, `Ov004_`, `Ov011_`, `Recipe_`, `Save_` or `Text_`, for example.

## Origin and licence

Until December 2026 the functions here and the headers `os.h`, `os_thread.h`, `os_printf.h`, `fx_vec.h` and
`fx_mtx.h` were copies from public projects for which we know of no licence. They were removed. What is
here now was written from the game's machine code and our own matched code, without consulting the old
files; `os_printf.h` and `fx_vec.h` were not needed any more. The names of the functions stayed: they are the SDK's.

Take nothing from a project without a clear licence. For new code and headers use our own matched code
and data, with a line of evidence, or a project with a clear licence (MIT, CC0) and name both.

The BIOS calls in `swi.h` follow Martin Korth's [GBATEK](https://problemkaputt.de/gbatek.htm), which
documents the hardware.
