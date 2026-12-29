#include "../game/model_commands.h"
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

/* The command selects one of two uniform scales. */
void NNSi_G3dFuncSbc_POSSCALE(G3dRenderState *state, int flag) {
    unsigned flags = state->flags;

    if (!(flags & G3D_STATE_NO_GE_COMMANDS) && !(flags & G3D_STATE_SKIP_DRAWING)) {
        Vec3 scale;

        if (flag == 0) {
            scale.x = scale.y = scale.z = state->positionScale;
        } else {
            scale.x = scale.y = scale.z = state->alternatePositionScale;
        }
        NNS_G3dGeBufferOP_N(0x1b, &scale, 3);
    }
    state->pc += 1;
}
