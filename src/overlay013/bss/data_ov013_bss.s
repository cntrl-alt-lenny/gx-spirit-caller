        .bss

; The loaded texts. The code also reaches gOv013_Work, which follows, from here; see AcademyScene in
; include/game/ov013_core.h.
        .global gOv013_Scene
gOv013_Scene:
        .space 0x3c
