#include "../game/texture_matrices.h"

typedef unsigned int u32;

void G3d_LoadTextureMatrix(Matrix44 *matrix) {
    *(u32 *)0x04000440 = 3;
    *(u32 *)0x04000458 = matrix->m[0] << 4;
    *(u32 *)0x04000458 = matrix->m[1] << 4;
    *(u32 *)0x04000458 = matrix->m[2] << 4;
    *(u32 *)0x04000458 = matrix->m[3] << 4;
    *(u32 *)0x04000458 = matrix->m[4] << 4;
    *(u32 *)0x04000458 = matrix->m[5] << 4;
    *(u32 *)0x04000458 = matrix->m[6] << 4;
    *(u32 *)0x04000458 = matrix->m[7] << 4;
    *(u32 *)0x04000458 = matrix->m[8] << 4;
    *(u32 *)0x04000458 = matrix->m[9] << 4;
    *(u32 *)0x04000458 = matrix->m[10] << 4;
    *(u32 *)0x04000458 = matrix->m[11] << 4;
    *(u32 *)0x04000458 = matrix->m[12];
    *(u32 *)0x04000458 = matrix->m[13];
    *(u32 *)0x04000458 = matrix->m[14];
    *(u32 *)0x04000458 = matrix->m[15];
}
