#include "../game/object3d.h"

void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z) {
    matrix->m[0] = x;
    matrix->m[1] = 0;
    matrix->m[2] = 0;
    matrix->m[3] = 0;
    matrix->m[4] = y;
    matrix->m[5] = 0;
    matrix->m[6] = 0;
    matrix->m[7] = 0;
    matrix->m[8] = z;
    matrix->m[9] = 0;
    matrix->m[10] = 0;
    matrix->m[11] = 0;
}
