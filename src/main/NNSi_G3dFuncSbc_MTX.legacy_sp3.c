#include "game/model_commands.h"
#include <nnsys/g3d_ge.h>
#include "game/library_objects.h"

typedef unsigned char u8;

/* The matrix command: loads the matrix in slot pc[1] of the stack, if the node shows. */
void NNSi_G3dFuncSbc_MTX(G3dRenderState *state) {
    if (!(state->flags & G3D_STATE_SKIP_DRAWING) && (state->flags & G3D_STATE_VISIBLE)) {
        u8 timing;
        int skip;
        int matrix;
        if (state->callback[G3D_SBC_MTX] != 0) {
            timing = state->callbackTiming[G3D_SBC_MTX];
        } else {
            timing = 0;
        }
        if (timing == 1) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_MTX](state);
            if (state->callback[G3D_SBC_MTX] != 0) {
                timing = state->callbackTiming[G3D_SBC_MTX];
            } else {
                timing = 0;
            }
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            matrix = state->pc[1];
            if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
                NNS_G3dGeBufferOP_N(0x14, &matrix, 1);
            }
        }
        if (timing == 3) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_MTX](state);
        }
    }
    state->pc += 2;
}
