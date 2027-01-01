#include "game/model_commands.h"
#include "game/model_callbacks.h"
#include "game/library_objects.h"

/* Runs the commands of a model until the last one. */
void G3dDrawInternal_Loop_(G3dRenderState *state) {
    do {
        int op;
        state->flags &= ~G3D_STATE_SKIP;
        op = *state->pc;
        gG3dSbcCommandFuncs[op & 0x1f](state, op & 0xe0);
    } while (!(state->flags & G3D_STATE_END));
}
