#include "game/model_commands.h"
#include "game/library_objects.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* Unless the stage 1 callback skips blending, visibility defaults to the command bit. */
void NNSi_G3dFuncSbc_NODE(G3dRenderState *state) {
    if (!(state->flags & G3D_STATE_SKIP_DRAWING)) {
        u8 nodeIndex;
        u8 timing;
        int skip;

        state->visibilityNode = state->pc[1];
        nodeIndex = state->visibilityNode;
        state->flags |= G3D_STATE_VISIBILITY_SET;
        state->visibilityResult = &state->tmpVisibilityResult;
        if (state->callback[G3D_SBC_NODE] != 0) {
            timing = state->callbackTiming[G3D_SBC_NODE];
        } else {
            timing = 0;
        }
        if (timing == 1) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_NODE](state);
            if (state->callback[G3D_SBC_NODE] != 0) {
                timing = state->callbackTiming[G3D_SBC_NODE];
            } else {
                timing = 0;
            }
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            G3dRenderObj *object = state->renderObj;

            if (object->visAnm == 0 || !(object->visHints[(u32)nodeIndex >> 5] & (1 << (nodeIndex & 0x1f))) ||
                !object->visAnmFunc(state->visibilityResult, object->visAnm, nodeIndex)) {
                *state->visibilityResult = state->pc[2] & 1;
            }
        }
        if (timing == 2) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_NODE](state);
            if (state->callback[G3D_SBC_NODE] != 0) {
                timing = state->callbackTiming[G3D_SBC_NODE];
            } else {
                timing = 0;
            }
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            if (*state->visibilityResult != 0) {
                state->flags |= G3D_STATE_VISIBLE;
            } else {
                state->flags &= ~G3D_STATE_VISIBLE;
            }
        }
        if (timing == 3) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_NODE](state);
        }
    }
    state->pc += 3;
}
