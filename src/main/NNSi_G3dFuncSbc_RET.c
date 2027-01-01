/* The last command of a model: calls the callback and ends the loop. */
#include "game/model_commands.h"
#include "game/library_objects.h"

void NNSi_G3dFuncSbc_RET(G3dRenderState *state) {
    if (state->callback[G3D_SBC_RET] != 0) {
        state->callback[G3D_SBC_RET](state);
    }
    state->flags |= G3D_STATE_END;
}
