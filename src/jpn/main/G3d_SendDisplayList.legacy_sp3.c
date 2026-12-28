#include "../game/model_callbacks.h"

extern void NNS_G3dGeSendDL(unsigned char *ptr, unsigned int count);

void G3d_SendDisplayList(G3dRenderState *state, int unused, G3dShape *shape,
        unsigned int unusedShapeIndex) {
    int timing;
    int skip;

    if (state->callback[G3D_SBC_SHP] != 0) {
        timing = state->callbackTiming[G3D_SBC_SHP];
    } else {
        timing = 0;
    }
    if (timing == 1) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_SHP](state);
        if (state->callback[G3D_SBC_SHP] != 0) {
            timing = state->callbackTiming[G3D_SBC_SHP];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (skip == 0) {
        if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
            NNS_G3dGeSendDL((unsigned char *)shape + shape->displayListOffset, shape->displayListSize);
        }
    }
    if (timing == 2) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_SHP](state);
        if (state->callback[G3D_SBC_SHP] != 0) {
            timing = state->callbackTiming[G3D_SBC_SHP];
        } else {
            timing = 0;
        }
    }
    if (timing == 3) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_SHP](state);
    }
}
