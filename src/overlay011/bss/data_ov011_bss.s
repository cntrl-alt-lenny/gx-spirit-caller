        .bss

; The loaded texts. The code also reaches gOv011_Map, which follows, from here; see MapScene in
; include/game/ov011_core.h.
        .global gOv011_MapScene
gOv011_MapScene:
        .space 0x3c
