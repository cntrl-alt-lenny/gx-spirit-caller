#include "../game/matrix_ops.h"

#pragma thumb on

asm void MTX_SetScale22_(int *matrix, int scaleX, int scaleY) {
    nofralloc
    stmia r0!, {r1}
    mov r1, #0
    str r2, [r0, #8]
    mov r2, #0
    stmia r0!, {r1, r2}
    bx lr
}

#pragma thumb reset
