#include "../game/model_globals.h"
#include "../game/model_commands.h"
#include "../game/model_resources.h"
#include "../game/geometry_commands.h"
#include "../game/model_matrices.h"

#include <nitro/fx_mtx.h>
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

/* Environment mapping: texture coordinates from the normals, as if the model mirrored the
 * texture. */
void NNSi_G3dFuncSbc_ENVMAP(G3dRenderState *state) {
    int timing, skip;
    int textureMode, texCoord, positionVector, textureMode2, positionVector2;
    int matrix[9];
    int scale[3];

    if (!(state->flags & G3D_STATE_SKIP_DRAWING) && (state->flags & G3D_STATE_VISIBLE)) {
        /* Texture coordinates made from normals. */
        if ((state->matResult->texImageParam & 0xc0000000) != 0x80000000) {
            state->matResult->texImageParam &= ~0xc0000000;
            state->matResult->texImageParam |= 0x80000000;
            /* The original addresses gG3dEnvMapTexImageParam from the preceding command. */
            *TexImageArgument(gG3dEnvmapTexParamCommand) = state->matResult->texImageParam;
            NNS_G3dGeBufferOP_N(gG3dEnvmapTexParamCommand[TEX_COMMAND], gG3dEnvMapTexImageParam, 1);
        }
        textureMode = 3;
        NNS_G3dGeBufferOP_N(0x10, &textureMode, 1);
        if (state->callback[G3D_SBC_ENVMAP] != 0) {
            timing = state->callbackTiming[G3D_SBC_ENVMAP];
        } else {
            timing = 0;
        }
        if (timing == 1) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_ENVMAP](state);
            if (state->callback[G3D_SBC_ENVMAP] != 0) {
                timing = state->callbackTiming[G3D_SBC_ENVMAP];
            } else {
                timing = 0;
            }
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            int width, height;

            height = state->matResult->height;
            width = state->matResult->width;
            scale[0] = width << 15;
            scale[1] = -height << 15;
            scale[2] = 0x10000;
            NNS_G3dGeBufferOP_N(0x1b, scale, 3);
            texCoord = (unsigned short)(short)(width << 3) |
                ((unsigned short)(short)(height << 3) << 16);
            NNS_G3dGeBufferOP_N(0x22, &texCoord, 1);
        }
        if (timing == 2) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_ENVMAP](state);
            if (state->callback[G3D_SBC_ENVMAP] != 0) {
                timing = state->callbackTiming[G3D_SBC_ENVMAP];
            } else {
                timing = 0;
            }
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            /* The material's own effect matrix. */
            unsigned char *materials = state->materials;
            unsigned int offset = ((G3dMaterialSet *)materials)->materials.entriesOffset;
            unsigned char *dict = (unsigned char *)&((G3dMaterialSet *)materials)->materials;
            G3dDictEntries *entries = (G3dDictEntries *)(dict + offset);
            unsigned char *entry = entries->data + entries->entrySize * state->pc[1];
            G3dMaterial *material = (G3dMaterial *)(materials + *(unsigned int *)entry);
            unsigned short flags = material->flags;

            if (flags & G3D_MAT_EFFECT_MTX) {
                unsigned char *data = (unsigned char *)(material + 1);

                if (!(flags & G3D_MAT_TEXMTX_SCALE_ONE)) {
                    data += 8;
                }
                if (!(flags & G3D_MAT_TEXMTX_ROT_ZERO)) {
                    data += 4;
                }
                if (!(flags & G3D_MAT_TEXMTX_TRANS_ZERO)) {
                    data += 8;
                }
                NNS_G3dGeBufferOP_N(0x18, data, 0x10);
            }
        }
        if (timing == 3) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_ENVMAP](state);
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            positionVector = 2;
            NNS_G3dGeBufferOP_N(0x10, &positionVector, 1);
            NNS_G3dGetCurrentMtx(0, matrix);
            textureMode2 = 3;
            NNS_G3dGeBufferOP_N(0x10, &textureMode2, 1);
            if (gG3dGlobal.flags & 1) {
                NNS_G3dGeBufferOP_N(0x1a, gNNS_G3dGlb_CameraMtx.m, 9);
                NNS_G3dGeBufferOP_N(0x1a, (int *)&gG3dGlobal_ModelRotation, 9);
                NNS_G3dGeBufferOP_N(0x1a, matrix, 9);
            } else if (gG3dGlobal.flags & 2) {
                NNS_G3dGeBufferOP_N(0x1a, gNNS_G3dGlb_CameraMtx.m, 9);
                NNS_G3dGeBufferOP_N(0x1a, matrix, 9);
            } else {
                NNS_G3dGeBufferOP_N(0x1a, matrix, 9);
            }
        }
        positionVector2 = 2;
        NNS_G3dGeBufferOP_N(0x10, &positionVector2, 1);
    }
    state->pc += 3;
}
