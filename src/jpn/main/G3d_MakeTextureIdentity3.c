/* G3d_MakeTextureIdentity3: frameless-leaf struct init (default tier). */
#include "../game/texture_matrices.h"

void G3d_MakeTextureIdentity3(int *p) {
    p[0] = 0x1000;
    p[1] = 0;
    p[4] = 0;
    p[5] = 0x1000;
    p[12] = 0;
    p[13] = 0;
}
