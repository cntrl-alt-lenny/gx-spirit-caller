/* NNSi_G3dFuncSbc_RET: calls the callback, then sets flag 0x20. */
#include "../game/model_commands.h"
#include "../game/library_objects.h"

void NNSi_G3dFuncSbc_RET(G3dRenderState *state) {
    if (state->callback[G3D_SBC_RET] != 0) {
        state->callback[G3D_SBC_RET](state);
    }
    state->flags |= 0x20;
}
