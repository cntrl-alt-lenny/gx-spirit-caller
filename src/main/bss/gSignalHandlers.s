        .bss

; A pointer, then unknown bytes up to the end of the variables.
        .global gGlobalDestructorChain
gGlobalDestructorChain:
        .space 0x20
