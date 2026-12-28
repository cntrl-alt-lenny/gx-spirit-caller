#include "../game/angle_tables.h"

#include <nitro/g3.h>
#include <nitro/os_cache.h>

#include "../game/object3d.h"

typedef long long s64;
typedef struct {
    signed int index : 10;
    signed int step : 10;
    signed int rest : 12;
} ColourStep;

typedef struct {
    u32 pad;
    ColourStep channel[COLOUR_CURVES];
} ColourTime;

typedef struct {
    int pad;
    struct {
        short tick, index;
    } channel[MATRIX_CURVES];
} MatrixTime;

typedef struct {
    signed int active : 1;
    signed int rest : 31;
    signed int index : 10;
    signed int more : 22;
} FrameTime;

extern void Object3d_SetTextureParameters(Object3d *object, ModelTexture *texture,
    ModelMaterial *material, int texgen, unsigned int address);
extern void Object3d_SetPaletteBase(unsigned int x, int mode);
extern const int gFixedPointShift;
#define REG_POLYGON_ATTR (*(volatile u32 *)0x040004a4)
#define REG_DIF_AMB      (*(volatile u32 *)0x040004c0)
#define REG_SPE_EMI      (*(volatile u32 *)0x040004c4)

static inline u16 rgb5(int r, int g, int b) {
    return r | (g << 5) | (b << 10);
}

static inline int fxMul(int a, int b, int shift) {
    return ((s64)a * b) >> shift;
}

/* Apply the material and its animated colours, texture and palette. Zero skips the draw. */
int Object3d_ApplyMaterial(Object3d *object, int materialIndex) {
    Object3d *parent = object->parent;
    int lights, alpha, cull, i;
    ModelMaterial *material;
    u16 c0, c1, c2, c3; /* diffuse, ambient, specular, emission */
    u32 attr = 0;

    if (object == 0) {
        return 0;
    }
    material = &object->model.materials[materialIndex];
    if (material == 0) {
        return 0;
    }
    if (!(object->materialMask & (1 << materialIndex))) {
        return 0;
    }
    alpha = material->alpha;
    if (object->drawAlphaZero) {
        alpha = 0;
    } else if (object->model.materials->unk46 == 1) {
        alpha = 0;
    } else if (object->zeroAlphaMask & (1 << materialIndex)) {
        alpha = 0;
    }
    if (object->useMaterialLights || !object->useLightMask) {
        lights = (material->lights[0] ? 1 : 0) | (material->lights[1] ? 2 : 0) |
            (material->lights[2] ? 4 : 0) | (material->lights[3] ? 8 : 0);
    } else {
        lights = object->lightMask;
    }
    c0 = rgb5(material->diffuse[0], material->diffuse[1], material->diffuse[2]);
    c1 = rgb5(material->ambient[0], material->ambient[1], material->ambient[2]);
    c2 = rgb5(material->specular[0], material->specular[1], material->specular[2]);
    c3 = rgb5(material->emission[0], material->emission[1], material->emission[2]);
    if (material->texture >= 0 && lights == 0) {
        c3 = 0x7fff;
    }
    if (material->texture >= 0) {
        if (object->ownDiffuse) {
            c0 = object->ownColours[0];
        }
        if (object->ownAmbient) {
            c1 = object->ownColours[1];
        }
        if (object->ownSpecular) {
            c2 = object->ownColours[2];
        }
        if (object->ownEmission) {
            c3 = object->ownColours[3];
        }
    }
    if (object->colourTracks) {
        ColourTime *time = &((ColourTime *)object->colourStates)[materialIndex];

        if (materialIndex < (u32)object->colourTracks->count) {
            ColourTrack *track = object->colourTracks->tracks[materialIndex];

            if (track && track->active) {
                u8 rgb[COLOUR_CURVES];

                for (i = 0; i < COLOUR_CURVES; i++) {
                    ColourCurve *curve = track->curves[i];
                    ColourStep *step = &time->channel[i];

                    rgb[i] = 0;
                    step->index = step->step / curve->duration;
                    if (step->index < curve->count) {
                        rgb[i] = curve->values[step->index];
                    }
                }
                c0 = rgb5(rgb[0], rgb[1], rgb[2]);
                c1 = rgb5(rgb[3], rgb[4], rgb[5]);
                c2 = rgb5(rgb[6], rgb[7], rgb[8]);
                c3 = rgb5(rgb[9], rgb[10], rgb[11]);
                alpha = rgb[12];
            }
        }
    }
    if (object->scaleAlpha && (object->alphaScaleMask & (1 << materialIndex))) {
        alpha = alpha * object->alpha / 31;
    }
    if (!object->drawAlphaZero && object->model.materials->unk46 == 0 &&
        !(object->zeroAlphaMask & (1 << materialIndex)) && alpha == 0) {
        return 0;
    }
    REG_DIF_AMB = c0 | (c1 << 16) | 0x8000;
    if (object->ownSpecular || object->ownEmission) {
        REG_SPE_EMI = c2 | (c3 << 16) | 0x8000;
    } else {
        REG_SPE_EMI = c2 | (c3 << 16);
    }
    gObject3dState.ambientColour = c1;
    cull = object->ownCull ? object->cull : material->cull;
    if (object->unk60_8) {
        attr |= 0x800;
    }
    if (object->unk60_9) {
        attr |= 0x8000;
    }
    if (object->polygonMode == 1) {
        attr |= 0x4000;
    }
    if (object->autoPolygonId) {
        object->polygonId = (short)gObject3dState.firstPolygonId + (short)gObject3dState.usedPolygonIds;
        gObject3dState.usedPolygonIds = (short)gObject3dState.usedPolygonIds + 1;
        if ((short)gObject3dState.usedPolygonIds >= (short)gObject3dState.polygonIdCount) {
            gObject3dState.usedPolygonIds = 0;
        }
    }
    lights |= object->polygonMode << 4;
    REG_POLYGON_ATTR = attr | (lights | (cull << 6)) | (object->polygonId << 24) | (alpha << 16);
    REG_MTX_MODE = MTX_MODE_TEXTURE;
    REG_MTX_IDENTITY = 0;
    if (object->matrixTracks && object->matrixTracks->tracks &&
        object->matrixTracks->tracks[materialIndex] &&
        object->matrixTracks->tracks[materialIndex]->active &&
        materialIndex < (u32)object->matrixTracks->count) {
        float values[MATRIX_CURVES];
        int v[MATRIX_CURVES];
        int matrix[12];
        int a, b, c, d;
        MatrixTime *time = &((MatrixTime *)object->matrixStates)[materialIndex];
        MatrixCurve **curves = object->matrixTracks->tracks[materialIndex]->curves;
        ModelTexture *tex;
        u16 angle;
        int w, h, sinv, cosv;

        for (i = 0; i < MATRIX_CURVES; i++) {
            values[i] = curves[i]->values[time->channel[i].index];
            v[i] = (int)(values[i] > 0.0f ? 0.5f + 4096.0f * values[i] : 4096.0f * values[i] -
                0.5f);
        }
        if (!parent) {
            tex = &object->model.textures[material->texture];
        } else {
            tex = &parent->model.textures[material->texture];
        }
        angle = (u16)(int)(8.0f * ((float)v[4] / 180.0f));
        w = tex->width;
        h = tex->height;
        sinv = gSinCosTable[(angle >> 4) * 2];
        cosv = gSinCosTable[(angle >> 4) * 2 + 1];
        a = fxMul(v[2], sinv, gFixedPointShift);
        b = fxMul(v[2], cosv, gFixedPointShift);
        c = fxMul(v[3], sinv, gFixedPointShift);
        d = fxMul(v[3], cosv, gFixedPointShift);
        DC_StoreRange(&a, 4);
        DC_StoreRange(&b, 4);
        DC_StoreRange(&c, 4);
        DC_StoreRange(&d, 4);
        matrix[0] = b;
        matrix[1] = c * -h / w;
        matrix[2] = 0;
        matrix[3] = a * w / h;
        matrix[4] = d;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        matrix[8] = 0;
        matrix[9] = (-a - b + v[2]) * w * 8 - fxMul(v[2], v[0], gFixedPointShift - 4) * w;
        matrix[10] = (c - d + v[3] + (2 << gFixedPointShift)) * h * 8 + fxMul(v[3], v[1],
            gFixedPointShift - 4) * h;
        matrix[11] = 0;
        DC_StoreRange(matrix, sizeof(matrix));
        G3_LoadMtx43(matrix);
    }
    REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
    {
        ModelTexture *texture = 0;
        u32 texaddr = 0;
        u32 paladdr = 0;
        int format;
        int texgen;

        if (object->parent && material->texture >= 0) {
            texture = &parent->model.textures[material->texture];
            if (texture) {
                format = texture->format;
                texaddr = texture->address;
            }
        } else if (material->texture >= 0) {
            texture = &object->model.textures[material->texture];
            if (texture) {
                int i;

                for (i = 0; i < OVERRIDE_COUNT; i++) {
                    if (material->texture == object->textureOverrides[i].index) {
                        texture = &object->textureOverrides[i].texture;
                        break;
                    }
                }
                format = texture->format;
                texaddr = texture->address;
            }
        }
        if (object->parent && material->palette >= 0) {
            ModelPalette *pal = &parent->model.palettes[material->palette];

            if (pal) {
                paladdr = pal->address;
            }
        } else if (material->palette >= 0) {
            int index = material->palette;
            ModelPalette *pal = &object->model.palettes[index];

            if (pal) {
                for (i = 0; i < OVERRIDE_COUNT; i++) {
                    if (index == object->paletteOverrides[i].index) {
                        pal = &object->paletteOverrides[i].palette;
                        break;
                    }
                }
                paladdr = pal->address;
            }
        }
        if (object->textureTracksOn && object->textureTracks) {
            FrameTime *time = &((FrameTime *)object->textureStates)[materialIndex];

            if (time->active && object->textureTracksOn == 1) {
                TextureTrack *track = object->textureTracks->tracks[materialIndex];

                if (track && track->active) {
                    int ti = track->textures[time->index];
                    int pi;

                    if (object->parent && ti >= 0) {
                        texture = &parent->model.textures[ti];
                        texaddr = texture->address;
                    } else {
                        texaddr = object->model.textures[ti].address;
                    }
                    pi = track->palettes[time->index];
                    if (object->parent && pi >= 0) {
                        paladdr = parent->model.palettes[pi].address;
                    } else {
                        paladdr = object->model.palettes[pi].address;
                    }
                }
            }
        }
        if (object->textureMatrices && object->textureMatrices[materialIndex]) {
            texgen = 3;
        } else {
            texgen = 1;
        }
        Object3d_SetTextureParameters(object, texture, material, texgen, texaddr);
        Object3d_SetPaletteBase(paladdr, format);
    }
    return 1;
}
