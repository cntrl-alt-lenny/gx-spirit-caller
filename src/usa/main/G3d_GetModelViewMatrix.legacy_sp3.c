#include "../game/model_globals.h"
#include "../game/model_commands.h"
#include "../game/model_matrices.h"

#include <nitro/types.h>

#include "../game/library_objects.h"

struct Mtx43;

/* Recalculate the model-view matrix only while flag 0x80 is clear. */
struct Mtx43 *G3d_GetModelViewMatrix(void) {
    if (!(gG3dGlobal.flags & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.flags |= 0x80;
    }
    return (struct Mtx43 *)&gG3dGlobal_SrtCameraMtx;
}
