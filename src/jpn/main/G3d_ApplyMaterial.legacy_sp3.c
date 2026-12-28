#include "../game/display_tables.h"

#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

extern G3dMatResult gG3dMaterialResults[];
extern G3dGlobal gG3dGlobal;

/* Recording stores results in any mode. Without that array, 0x40 can cache a result.
 * Both 0x20 and 0x40 can reuse one. */
void G3d_ApplyMaterial(G3dRenderState *state, int mode, G3dMaterial *material, unsigned int materialIndex) {
    int timing;
    int skip;
    G3dMatResult *result;

    state->material = materialIndex;
    state->flags |= G3D_STATE_MATERIAL_SET;
    state->matResult = &state->tmpMatResult;
    if (state->callback[G3D_SBC_MAT] != 0) {
        timing = state->callbackTiming[G3D_SBC_MAT];
    } else {
        timing = 0;
    }
    if (timing == 1) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_MAT](state);
        if (state->callback[G3D_SBC_MAT] != 0) {
            timing = state->callbackTiming[G3D_SBC_MAT];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (skip == 0) {
        G3dMatResult *recorded = state->renderObj->recordedMaterials;

        if (recorded != 0 && !(state->flags & G3D_STATE_RECORD)) {
            result = &recorded[materialIndex];
        } else if ((mode == 0x20 || mode == 0x40) &&
            (state->matCached[materialIndex >> 5] & (1 << (materialIndex & 31)))) {
            if (recorded != 0) {
                result = &recorded[materialIndex];
            } else {
                result = &gG3dMaterialResults[materialIndex];
            }
        } else {
            if (recorded != 0) {
                state->matCached[materialIndex >> 5] |= 1 << (materialIndex & 31);
                result = &state->renderObj->recordedMaterials[materialIndex];
            } else if (mode == 0x40) {
                state->matCached[materialIndex >> 5] |= 1 << (materialIndex & 31);
                result = &gG3dMaterialResults[materialIndex];
            } else {
                result = &state->tmpMatResult;
            }
            result->flags = 0;
            {
                unsigned char *materials = state->materials;
                unsigned char *dict = materials + 4;
                unsigned int offset = ((G3dMaterialSet *)materials)->materials.entriesOffset;
                unsigned char *entries = dict + offset;
                unsigned char *data = materials + *(unsigned int *)(entries +
                    *(unsigned short *)entries * materialIndex + 4);

                if (((G3dMaterial *)data)->flags & G3D_MAT_WIREFRAME) {
                    result->flags |= G3D_RESULT_WIREFRAME;
                }
            }
            {
                /* Bits the material does not own come from the global defaults. */
                unsigned int mask = gG3dMatColorOwnMasks[(material->flags >> 6) & 7];

                result->diffAmb = (gG3dGlobal.diffAmb & ~mask) | (material->diffAmb & mask);
                mask = gG3dMatColorOwnMasks[(material->flags >> 9) & 7];
                result->specEmi = (gG3dGlobal.specEmi & ~mask) | (material->specEmi & mask);
                result->polygonAttr = (gG3dGlobal.polygonAttr & ~material->polygonAttrMask) |
                    (material->polygonAttr & material->polygonAttrMask);
            }
            result->texImageParam = material->texImageParam;
            result->plttBase = material->plttBase;
            if (material->flags & G3D_MAT_TEXMTX_USE) {
                unsigned char *data = (unsigned char *)(material + 1);

                if (!(material->flags & G3D_MAT_TEXMTX_SCALE_ONE)) {
                    result->scaleS = *(int *)data;
                    result->scaleT = *(int *)(data + 4);
                    data += 8;
                } else {
                    result->flags |= G3D_RESULT_SCALE_ONE;
                }
                if (!(material->flags & G3D_MAT_TEXMTX_ROT_ZERO)) {
                    result->rotSin = *(short *)data;
                    result->rotCos = *(short *)(data + 2);
                    data += 4;
                } else {
                    result->flags |= G3D_RESULT_ROT_ZERO;
                }
                if (!(material->flags & G3D_MAT_TEXMTX_TRANS_ZERO)) {
                    result->transS = *(int *)data;
                    result->transT = *(int *)(data + 4);
                } else {
                    result->flags |= G3D_RESULT_TRANS_ZERO;
                }
                result->flags |= G3D_RESULT_TEXMTX;
            }
            {
                G3dRenderObj *obj = state->renderObj;

                if (obj->matAnm != 0 && (obj->matHints[materialIndex >> 5] & (1 << (materialIndex & 31)))) {
                    obj->matAnmFunc(result, obj->matAnm, materialIndex);
                }
            }
            if (result->flags & G3D_RESULT_TEXMTX_TO_SEND) {
                result->width = material->width;
                result->height = material->height;
                result->magW = material->magW;
                result->magH = material->magH;
            }
        }
        state->matResult = result;
    }
    if (timing == 2) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_MAT](state);
        if (state->callback[G3D_SBC_MAT] != 0) {
            timing = state->callbackTiming[G3D_SBC_MAT];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (skip == 0) {
        result = state->matResult;
        /* Alpha 0 draws nothing. A wireframe material with another alpha is sent with 0. */
        if (result->polygonAttr & 0x1f0000) {
            if (result->flags & G3D_RESULT_WIREFRAME) {
                result->polygonAttr &= ~0x1f0000;
            }
            state->flags &= ~G3D_STATE_TRANSPARENT;
            if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
                unsigned int args[7];

                args[0] = 0x293130; /* DIF_AMB, SPE_EMI, POLYGON_ATTR */
                args[1] = result->diffAmb;
                args[2] = result->specEmi;
                args[3] = result->polygonAttr;
                args[4] = 0x2b2a; /* TEXIMAGE_PARAM, PLTT_BASE */
                args[5] = result->texImageParam;
                args[6] = result->plttBase;
                NNS_G3dGeBufferOP_N(args[0], &args[1], 6);
                if (result->flags & G3D_RESULT_TEXMTX_TO_SEND) {
                    state->sendTexMtx(result);
                }
            }
        } else {
            state->flags |= G3D_STATE_TRANSPARENT;
        }
    }
    if (timing == 3) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_MAT](state);
    }
}
