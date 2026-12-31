        .bss

; The code also reaches gOv006_PackPage from here; see PackPageMemory in include/game/ov006_core.h.
        .global gOv006_PackPageDestructor
gOv006_PackPageDestructor:
        .space 0xc
