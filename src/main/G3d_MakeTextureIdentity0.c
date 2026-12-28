#include "game/matrix44.h"

/* Reset the two texture axes and their translation. Leave all other entries alone. */
void G3d_MakeTextureIdentity0(Matrix44 *matrix) {
    matrix->m[0] = 0x1000;
    matrix->m[1] = 0;
    matrix->m[4] = 0;
    matrix->m[5] = 0x1000;
    matrix->m[12] = 0;
    matrix->m[13] = 0;
}
