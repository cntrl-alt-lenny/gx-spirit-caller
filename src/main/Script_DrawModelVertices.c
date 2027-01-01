#include "game/hw_registers.h"
#include "game/display_load.h"
#include "game/script_views.h"
#include "game/script_player.h"
#include "game/script_objects.h"
#include "game/angle_tables.h"
#include "game/display_tables.h"

/* The matrix header uses a different u32 typedef from the script headers. */
typedef struct MtxFx33 {
    fx32 m[9];
} MtxFx33;

extern void MTX_RotX33_(MtxFx33 *p, int b, int a);
extern void MTX_RotY33_(MtxFx33 *p, int b, int a);
extern void MTX_RotZ33_(MtxFx33 *p, int b, int a);

/* Draws a mesh model: sets its position, rotation, scale, texture and polygon id, then sends
 * its vertices (triangles without, quads with texture coordinates). */
int Script_DrawModelVertices(ScriptModel *model) {
    MtxFx33 rot;
    Matrix43 world;
    const ScriptVertex *v = model->mesh.vertices;
    const ScriptUV *uv = model->mesh.texCoords;
    int polygonId = 0;
    DrawState *state = (DrawState *)gScriptModelPool;
    int a, i, j, k, n;

    REG_MTX_PUSH = 0;
    {
        int x = model->pos.x + model->shake.x;
        int z = model->pos.z + model->shake.z;
        int y = model->pos.y + model->shake.y;

        REG_MTX_TRANS = x;
        REG_MTX_TRANS = y;
        REG_MTX_TRANS = z;
    }
    if (model->rot.x || model->rot.y || model->rot.z) {
        a = (unsigned short)(model->rot.z << 4);
        if (a) {
            a >>= 4;
            MTX_RotZ33_(&rot, gSinCosTable[a * 2], gSinCosTable[a * 2 + 1]);
            G3_MultMtx33(&rot);
        }
        a = (unsigned short)(model->rot.y << 4);
        if (a) {
            a >>= 4;
            MTX_RotY33_(&rot, gSinCosTable[a * 2], gSinCosTable[a * 2 + 1]);
            G3_MultMtx33(&rot);
        }
        a = (unsigned short)(model->rot.x << 4);
        if (a) {
            a >>= 4;
            MTX_RotX33_(&rot, gSinCosTable[a * 2], gSinCosTable[a * 2 + 1]);
            G3_MultMtx33(&rot);
        }
    }
    if (model->scale.x != SCALE_ONE || model->scale.y != SCALE_ONE || model->scale.z != SCALE_ONE) {
        int x = model->scale.x, z = model->scale.z, y = model->scale.y;

        REG_MTX_SCALE = x;
        REG_MTX_SCALE = y;
        REG_MTX_SCALE = z;
    }
    if (model->billboard) {
        Script_GetBillboardMatrix(&world);
        G3_MultMtx43(&world);
    }
    REG_DIF_AMB = 0x7fff7fff;
    REG_SPE_EMI = 0x4210;
    if (model->mesh.texture && model->mesh.texCoords) {
        int transparent = 0;

        if (model->mesh.textureFlags & 1) {
            transparent = 1;
        }
        REG_TEXIMAGE_PARAM = ((u32)model->mesh.textureAddress >> 3) |
            (model->mesh.format << 26) | 0x40000000 |
            (model->mesh.sizeS << 20) | (model->mesh.sizeT << 23) | (transparent << 29);
        a = model->mesh.paletteAddress;
        if (a < 0) {
            a = 0;
        }
        REG_PLTT_BASE = (unsigned int)a >> (4 - (model->mesh.format == 2));
    } else {
        REG_TEXIMAGE_PARAM = 0;
    }
    switch (model->idMode) {
    case MODEL_ID_AUTO:             /* meshes keep the initial zero */
        break;
    case MODEL_ID_CYCLE: {
        int start = state->first;
        int count = state->drawCounter;

        state->drawCounter = count + 1;
        polygonId = start + count;
        if (state->drawCounter >= state->count) {
            state->drawCounter = 0;
        }
        break;
    }
    case MODEL_ID_OFFSET:
        polygonId = state->offsetBase + model->idOffset;
        break;
    }
    a = (model->depthUpdate || model->unscaled) ? 0x800 : 0;
    REG_POLYGON_ATTR = a | 0x81 | (polygonId << 24) | ((model->alpha.x >> 4) << 16);
    REG_BEGIN_VTXS = model->mesh.primitive;
    REG_NORMAL = 0x10000;
    switch (model->mesh.primitive) {
    case MESH_TRIANGLES:
        for (i = 0; i < model->mesh.count; i++) {
            for (j = 0; j < 3; j++) {
                int n = j + i * 3;
                unsigned int x = (unsigned short)v[n].x;
                unsigned int y = (unsigned short)v[n].y;
                unsigned int z = (unsigned short)v[n].z;

                REG_VTX_16 = x | (y << 16);
                REG_VTX_16 = z;
            }
        }
        break;
    case MESH_QUADS: {
        i = 0;
        if (model->mesh.count > 0) {
            k = 0;
            do {
                for (j = 0; j < 4; j++) {
                    n = j + k;
                    if (model->mesh.texture && model->mesh.texCoords) {
                        short u = (short)((gTextureSizeTexels[model->mesh.sizeS] * uv[n].u) >> 8);
                        short t = (short)((gTextureSizeTexels[model->mesh.sizeT] * uv[n].v) >> 8);

                        REG_TEXCOORD =
                            (unsigned short)u | ((unsigned short)t << 16);
                    }
                    {
                        unsigned int x = (unsigned short)v[n].x;
                        unsigned int y = (unsigned short)v[n].y;
                        unsigned int z = (unsigned short)v[n].z;

                        REG_VTX_16 = x | (y << 16);
                        REG_VTX_16 = z;
                    }
                }
                i++;
                k += 4;
            } while (i < model->mesh.count);
        }
        break;
    }
    case 2:
    case 3:
        break;
    }
    REG_END_VTXS = 0;
    REG_MTX_POP = 1;
    return 1;
}
