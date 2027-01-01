#include "game/model_globals.h"
#include "game/model_commands.h"
#include "game/model_matrices.h"

#include <nitro/types.h>

#include "game/library_objects.h"

struct Mtx43;

/* The camera and scale matrix. It is worked out on first use; the flag 0x80 says that it is up to
 * date. */
struct Mtx43 *G3d_GetModelViewMatrix(void) {
    if (!(gG3dGlobal.flags & 0x80)) {
        calcSrtCameraMtx_();
        gG3dGlobal.flags |= 0x80;
    }
    return (struct Mtx43 *)&gG3dGlobal_SrtCameraMtx;
}
