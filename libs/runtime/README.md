# libs/runtime/

Headers for the C library and for what the compiler adds to every program. The code itself is in
`src/main/`: the start of the program in `Entry.c`, text and number functions such as
`Runtime_GetStringLength.c` and `long2str.c`, and the arithmetic helpers in `_dadd.s`, `_u32_div_f.s` and
the like.

`tools/configure.py` adds every `include/` folder under `libs/` to the search path, so the headers are
included as `<runtime/…>`.

| Header | What |
|---|---|
| `runtime.h` | `Entry`, `main` and the callback of the autoload |
| `sinit.h` | `__register_global_object`, for the constructors below |
| `intrinsics.h` | `__memcpy`, which the compiler expands in place |
| `string.h`, `string_compare.h`, `string_size.h` | copying, comparing, searching and measuring text and memory |
| `stdio.h` | text and numbers |

## Constructors of global objects

For each file with C++ objects that need a constructor, the compiler makes one function,
`__sinit_…`. It constructs the object and hands its destructor to `__register_global_object`
(`src/main/__register_global_object.c`).

`Entry` runs those of main. `FS_StartOverlay` (`src/main/FS_StartOverlay.legacy.c`) runs those of an
overlay after loading it.

In the overlays most of them are written out in C, in files called `sinit_ovNNN_….c`.
`src/overlay005/sinit_ov005_021b16e4.c` is the pattern. The pragmas in it put the function into the
section `.init`.
