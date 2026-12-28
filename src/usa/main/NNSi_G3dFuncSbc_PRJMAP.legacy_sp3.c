#include <nitro/g3.h>
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

/* gG3dPrjmapTexParamCommand (the TEXIMAGE_PARAM command, 0x2a) and gG3dPrjMapTexImageParam (its
 * argument) are two words, each defined as an array of one. The command is declared here as two,
 * larger than its definition, so that element 1 writes the argument; declared as defined, the bytes
 * differ. */
extern int gG3dPrjmapTexParamCommand[2];
extern int gG3dPrjMapTexImageParam;
extern int gG3dPrjMapTexMtx[];
extern G3dGlobal gG3dGlobal;
extern int gG3dGlobal_BasePosition[], gG3dGlobal_ModelRotation[];
struct MtxFx43;
extern struct MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void NNS_G3dGetCurrentMtx(void *position, void *direction);

static inline unsigned int packTexCoord(int s, int t) {
    return (unsigned short)(short)(s >> 8) | ((unsigned short)(short)(t >> 8) << 16);
}

/* Projection mapping: the texture matrix turns vertex positions into texture coordinates, as if the
 * texture were thrown onto the model. */
void NNSi_G3dFuncSbc_PRJMAP(G3dRenderState *state) {
    int timing, skip;
    int width, height;
    int initial[12];
    int matrix[16];
    int storeSlot, origin, positionVector, restoreSlot;

    if (!(state->flags & G3D_STATE_SKIP_DRAWING) && (state->flags & G3D_STATE_VISIBLE)) {
        NNS_G3dGetCurrentMtx(initial, 0);
        /* The current matrix is kept in slot 30 and taken back at the end. */
        storeSlot = 0x1e;
        NNS_G3dGeBufferOP_N(0x13, &storeSlot, 1);
        /* Texture coordinates made from vertex positions. */
        if ((state->matResult->texImageParam & 0xc0000000) != 0xc0000000) {
            state->matResult->texImageParam &= 0x3fffffff;
            state->matResult->texImageParam |= 0xc0000000;
            gG3dPrjmapTexParamCommand[1] = state->matResult->texImageParam;
            NNS_G3dGeBufferOP_N(gG3dPrjmapTexParamCommand[0], &gG3dPrjMapTexImageParam, 1);
        }
        timing = state->callback[G3D_SBC_PRJMAP] ? state->callbackTiming[G3D_SBC_PRJMAP] : 0;
        if (timing == 1) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_PRJMAP](state);
            timing = state->callback[G3D_SBC_PRJMAP] ? state->callbackTiming[G3D_SBC_PRJMAP] : 0;
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (!skip) {
            width = state->matResult->width;
            height = state->matResult->height;
            gG3dPrjMapTexMtx[0] = width << 15;
            gG3dPrjMapTexMtx[5] = (-height) << 15;
            gG3dPrjMapTexMtx[12] = width << 15;
            gG3dPrjMapTexMtx[13] = height << 15;
            NNS_G3dGeBufferOP_N(0x16, gG3dPrjMapTexMtx, 0x10);
        }
        if (timing == 2) {
            state->flags &= ~G3D_STATE_SKIP;
            state->callback[G3D_SBC_PRJMAP](state);
            timing = state->callback[G3D_SBC_PRJMAP] ? state->callbackTiming[G3D_SBC_PRJMAP] : 0;
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (!skip) {
            /* The material's own effect matrix. */
            unsigned char *materials = state->materials;
            unsigned char *entries =
                materials + 4 + ((G3dMaterialSet *)materials)->materials.entriesOffset;
            G3dMaterial *material = (G3dMaterial *)(materials + *(unsigned int *)(entries +
                *(unsigned short *)entries * state->pc[1] + 4));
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
            state->callback[G3D_SBC_PRJMAP](state);
            skip = state->flags & G3D_STATE_SKIP;
        } else {
            skip = 0;
        }
        if (!skip) {
            if (gG3dGlobal.flags & 1) {
                NNS_G3dGeBufferOP_N(0x1c, gG3dGlobal_BasePosition, 3);
                NNS_G3dGeBufferOP_N(0x1a, gG3dGlobal_ModelRotation, 9);
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            } else if (gG3dGlobal.flags & 2) {
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            } else {
                NNS_G3dGeBufferOP_N(0x19, NNS_G3dGlbGetInvV(), 12);
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            }
            NNS_G3dGeFlushBuffer();
            /* With the projection set to identity, the clip matrix is the position matrix. */
            *(int *)0x04000440 = 0;
            *(int *)0x04000444 = 0;
            *(int *)0x04000454 = 0;
            while (G3X_GetClipMtx(matrix)) {
            }
            *(int *)0x04000448 = 1;
            *(int *)0x04000440 = 3;
            NNS_G3dGeBufferOP_N(0x16, matrix, 0x10);
            origin = packTexCoord(matrix[12] >> 4, matrix[13] >> 4);
            NNS_G3dGeBufferOP_N(0x22, &origin, 1);
        }
        positionVector = 2;
        NNS_G3dGeBufferOP_N(0x10, &positionVector, 1);
        restoreSlot = 0x1e;
        NNS_G3dGeBufferOP_N(0x14, &restoreSlot, 1);
    }
    state->pc += 3;
}
