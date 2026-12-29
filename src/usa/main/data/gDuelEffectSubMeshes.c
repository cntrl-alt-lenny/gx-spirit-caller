/* The four quads used by the duel sub-screen models. */
#include "../../game/script_objects.h"

ScriptMeshData gDuelEffectSubMeshes[] = {
    { MESH_QUADS, 1, gDuelEffectSubMeshVertices0, gDuelEffectSubMeshTexCoords0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, gDuelEffectSubMeshVertices1, gDuelEffectSubMeshTexCoords1,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, gDuelEffectSubMeshVertices1, gDuelEffectSubMeshTexCoords2,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, gDuelEffectSubMeshVertices3.vertices, gDuelEffectSubMeshTexCoords0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
};
