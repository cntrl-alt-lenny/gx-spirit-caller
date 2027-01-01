#include "game/hw_registers.h"
#include "game/texture_matrices.h"

void G3d_LoadTextureMatrix(Matrix44 *matrix) {
    REG_MTX_MODE = 3;
    REG_MTX_LOAD_4X4 = matrix->m[0] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[1] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[2] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[3] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[4] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[5] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[6] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[7] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[8] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[9] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[10] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[11] << 4;
    REG_MTX_LOAD_4X4 = matrix->m[12];
    REG_MTX_LOAD_4X4 = matrix->m[13];
    REG_MTX_LOAD_4X4 = matrix->m[14];
    REG_MTX_LOAD_4X4 = matrix->m[15];
}
