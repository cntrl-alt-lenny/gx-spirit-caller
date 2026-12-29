#include "../game/matrix_ops.h"

#pragma thumb on

asm void MTX_Rot22_(int *matrix, int sinAngle, int cosAngle) {
    nofralloc
    str r2, [r0, #0]
    str r1, [r0, #4]
    neg r1, r1
    str r1, [r0, #8]
    str r2, [r0, #12]
    bx lr
}

#pragma thumb reset
