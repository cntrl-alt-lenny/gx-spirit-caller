#include "game/script_assets.h"

extern unsigned char gEffectNumberQuadVertices0[];
extern unsigned short gEffectNumberQuadVertices1[];
extern unsigned char gEffectNumberQuadTexCoords[];

struct EffectMeshes gEffectNumberMeshes = {
    {
        { MESH_QUADS, 1, (const u16 *)gEffectNumberQuadVertices0, (const short *)gEffectNumberQuadTexCoords,
          0, 1, 2, 2, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gEffectNumberQuadVertices1, (const short *)gEffectNumberQuadTexCoords,
          0, 1, 2, 2, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
    },
};
