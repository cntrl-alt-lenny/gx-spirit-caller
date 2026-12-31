#include "../game/model_commands.h"
#include "../game/model_callbacks.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void NNSi_G3dFuncSbc_MAT(G3dRenderState *state, int options) {
    u32 flags = state->flags;
    if (!(flags & G3D_STATE_SKIP_DRAWING)) {
        int materialIndex = state->pc[1];
        if ((flags & G3D_STATE_VISIBLE) || !(flags & G3D_STATE_MATERIAL_SET) ||
            materialIndex != state->material) {
            u8 *materials = state->materials;
            u8 *base = (u8 *)&((G3dMaterialSet *)materials)->materials;
            u32 offset = ((G3dMaterialSet *)materials)->materials.entriesOffset;
            G3dDictEntries *entries = (G3dDictEntries *)(base + offset);
            u8 *entry = entries->data + entries->entrySize * materialIndex;
            G3dMaterial *material = (G3dMaterial *)(materials + *(u32 *)entry);

            gG3dMaterialFuncs[material->kind](state, options, material, materialIndex);
        }
    }
    state->pc += 2;
}
