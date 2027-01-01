/* Poll for each requested matrix. Copy the position result from 4x4 to 4x3
 * and read the vector matrix directly. Either output may be null. */

#include "game/hw_registers.h"
#include "game/model_resources.h"
#include <nitro/g3.h>
#include <nnsys/g3d_ge.h>

struct MtxFx43;
extern void MTX_Copy44To43_(void *src, struct MtxFx43 *dst);
extern int G3X_GetVectorMtx(int *out);

void NNS_G3dGetCurrentMtx(void *position, void *vector) {
    unsigned char mtxbuf[0x40];

    NNS_G3dGeFlushBuffer();
    REG_MTX_MODE = 0;
    REG_MTX_PUSH = 0;
    REG_MTX_IDENTITY = 0;

    if (position != 0) {
        do {
        } while (G3X_GetClipMtx(mtxbuf) != 0);
        MTX_Copy44To43_(mtxbuf, position);
    }

    if (vector != 0) {
        do {
        } while (G3X_GetVectorMtx(vector) != 0);
    }

    REG_MTX_POP = 1;
    REG_MTX_MODE = 2;
}
