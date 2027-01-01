#include "game/model_commands.h"
#include "game/model_resources.h"
#include "game/library_objects.h"

typedef unsigned char u8;

/* Sends a list of 3D commands; the command holds its distance from here and its size in bytes. */
void NNSi_G3dFuncSbc_CALLDL(G3dRenderState *state) {
    int timing;
    int skip;

    if (state->callback[G3D_SBC_CALLDL] != 0) {
        timing = state->callbackTiming[G3D_SBC_CALLDL];
    } else {
        timing = 0;
    }
    if (timing == 1) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_CALLDL](state);
        if (state->callback[G3D_SBC_CALLDL] != 0) {
            timing = state->callbackTiming[G3D_SBC_CALLDL];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (!(state->flags & G3D_STATE_NO_GE_COMMANDS) && skip == 0) {
        u8 *pc = state->pc;
        NNS_G3dGeSendDL(pc + (pc[1] | (pc[2] << 8) | (pc[3] << 16) | (pc[4] << 24)),
                      pc[5] | (pc[6] << 8) | (pc[7] << 16) | (pc[8] << 24));
    }
    if (timing == 3) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_CALLDL](state);
    }
    state->pc = state->pc + 9;
}
