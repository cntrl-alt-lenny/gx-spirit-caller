        .bss

; The code also reaches gOv006_RecipePage from here; see RecipePageMemory in
; include/game/ov006_core.h.
        .global gOv006_RecipePageDestructor
gOv006_RecipePageDestructor:
        .space 0xc
