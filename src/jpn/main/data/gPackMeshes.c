/* Pack and card quads with separate texture and palette addresses. */
#include "../../game/script_assets.h"

extern unsigned char gPackMeshVertices0[];
extern unsigned char gPackMeshVertices1[];
extern unsigned char gPackMeshTexCoords0[];

/* Packed strings. The descriptors below select the files for each asset. */
struct {
    char pack01[17];
    char card0000[31];
} gPackMeshTexturePaths = {
    "/Pack/pack01.5tx",
    "/card128/0000.5tx",
};

struct PackMeshes gPackMeshes = {
    {
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices0, (const short *)gPackMeshTexCoords0,
          gPackMeshTexturePaths.pack01, 5, 3, 4, 0, 0x17000, 0x0,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          gPackMeshTexturePaths.card0000, 5, 4, 4, 0, 0x15000, 0xb700,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          0, 5, 4, 4, 0, 0x14000, 0xa200,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          0, 5, 4, 4, 0, 0x13000, 0x8d00,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          0, 5, 4, 4, 0, 0x12000, 0x7800,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          0, 5, 4, 4, 0, 0x11000, 0x6300,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)gPackMeshVertices1, (const short *)gPackMeshTexCoords0,
          0, 5, 4, 4, 0, 0x10000, 0x4e00,
          { 0, 0, 0 }, 0 },
    },
};
