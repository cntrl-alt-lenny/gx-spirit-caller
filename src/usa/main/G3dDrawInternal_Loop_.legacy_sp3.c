#include "../game/library_objects.h"

extern void (*gG3dSbcCommandFuncs[])(G3dRenderState *state, int mode);

void G3dDrawInternal_Loop_(G3dRenderState *state) {
    do {
        int op;
        state->flags &= ~G3D_STATE_SKIP;
        op = *state->pc;
        gG3dSbcCommandFuncs[op & 0x1f](state, op & 0xe0);
    } while (!(state->flags & 0x20));
}
