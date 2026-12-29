#include "../game/model_commands.h"
#include "../game/library_objects.h"

/* The command that does nothing but call its callback. */
void NNSi_G3dFuncSbc_NOP(G3dRenderState *state) {
    if (state->callback[G3D_SBC_NOP] != 0) {
        state->callback[G3D_SBC_NOP](state);
    }
    state->pc++;
}
