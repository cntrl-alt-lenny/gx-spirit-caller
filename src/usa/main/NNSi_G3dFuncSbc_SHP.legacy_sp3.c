#include "../game/model_commands.h"
#include "../game/model_callbacks.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void NNSi_G3dFuncSbc_SHP(G3dRenderState *state, int options) {
    if (!(state->flags & G3D_STATE_SKIP_DRAWING) && (state->flags & G3D_STATE_VISIBLE) && !(state->flags & G3D_STATE_TRANSPARENT)) {
        G3dDictionary *dict = (G3dDictionary *)state->shapeDictionary;
        u32 index = state->pc[1];
        G3dDictEntries *entries = (G3dDictEntries *)((u8 *)dict + dict->entriesOffset);
        u32 offset = *(u32 *)(entries->data + entries->entrySize * index);
        G3dShape *shape = (G3dShape *)((u8 *)dict + offset);

        gG3dShapeFuncs[shape->kind](state, options, shape, index);
    }
    state->pc += 2;
}
