/* The four quads used by the duel sub-screen models. */
#include "../../game/script_objects.h"

extern unsigned char gDuelEffectSubMeshVertices0[];
extern unsigned char gDuelEffectSubMeshVertices1[];
extern unsigned char gDuelEffectSubMeshVertices3[];
extern unsigned char gDuelEffectSubMeshTexCoords0[];
extern unsigned char gDuelEffectSubMeshTexCoords1[];
extern unsigned char gDuelEffectSubMeshTexCoords2[];

ScriptMeshData gDuelEffectSubMeshes[] = {
    { MESH_QUADS, 1, (const u16 *)gDuelEffectSubMeshVertices0, (const short *)gDuelEffectSubMeshTexCoords0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)gDuelEffectSubMeshVertices1, (const short *)gDuelEffectSubMeshTexCoords1,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)gDuelEffectSubMeshVertices1, (const short *)gDuelEffectSubMeshTexCoords2,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)gDuelEffectSubMeshVertices3, (const short *)gDuelEffectSubMeshTexCoords0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
};
