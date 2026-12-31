; The first variables of overlay 22. The code also reaches gOv022_GameOver, which follows, from the
; first one; see GameOverMemory in include/game/ov022_core.h.

        .bss

        .global gOv022_Allocator
gOv022_Allocator:
        .space 0x10
        .global gOv022_PaletteProxy
gOv022_PaletteProxy:
        .space 0x14
        .global gOv022_ImageProxy
gOv022_ImageProxy:
        .space 0x24
