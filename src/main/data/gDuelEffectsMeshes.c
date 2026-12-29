#include "game/script_assets.h"

#pragma pool_strings on

extern unsigned short gDuelEffectsMesh0Vertices[];
extern unsigned short gDuelEffectsMesh1Vertices[];
extern unsigned short gDuelEffectsMesh2Vertices[];
extern unsigned short gDuelEffectsMesh3Vertices[];
extern unsigned short gDuelEffectsMesh10Vertices[];
extern unsigned short gDuelEffectsMesh14Vertices[];
extern unsigned short gDuelEffectsMesh15Vertices[];
extern unsigned short gDuelEffectsMesh16Vertices[];
extern unsigned short gDuelEffectsMesh4Vertices[];
extern unsigned short gDuelEffectsMesh6Vertices[];
extern unsigned short gDuelEffectsMesh7Vertices[];
extern short gDuelEffectsMesh0TexCoords[];
extern short gDuelEffectsMesh1TexCoords[];
extern short gDuelEffectsMesh2TexCoords[];
extern short gDuelEffectsMesh3TexCoords[];
extern short gDuelEffectsMesh8TexCoords[];
extern short gDuelEffectsMesh14TexCoords[];

/* The card path follows the field path without a separate mesh pointer. */
static struct {
    char field[sizeof("/duel3d/field_3d.5tx")];
    char card[sizeof("/card16/0000.5tx")];
    char blue[sizeof("/duel3d/cursor_blue.5tx")];
    char red[sizeof("/duel3d/cursor_red.5tx")];
} paths = {
    "/duel3d/field_3d.5tx", "/card16/0000.5tx",
    "/duel3d/cursor_blue.5tx", "/duel3d/cursor_red.5tx",
};

__declspec(align(16)) struct DuelMeshes gDuelEffectsMeshes = {
    {
        { MESH_QUADS, 1, gDuelEffectsMesh0Vertices, gDuelEffectsMesh0TexCoords,
          paths.field, 4, 5, 5, 0, 0x30000, 0x2a00, { 0, -32, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh1Vertices, gDuelEffectsMesh1TexCoords,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh2Vertices, gDuelEffectsMesh2TexCoords,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh3TexCoords,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh4Vertices, gDuelEffectsMesh1TexCoords,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh4Vertices, gDuelEffectsMesh2TexCoords,
          paths.red, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh6Vertices, gDuelEffectsMesh1TexCoords,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh7Vertices, gDuelEffectsMesh3TexCoords,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh8TexCoords,
          0, 5, 4, 4, 0, 0x17000, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh8TexCoords,
          0, 5, 4, 4, 0, 0x16000, 0x1500, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh10Vertices, gDuelEffectsMesh3TexCoords,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh8TexCoords,
          0, 5, 4, 4, 0, 0x15000, 0xeb00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh8TexCoords,
          0, 5, 4, 4, 0, 0x14000, 0xd600, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, gDuelEffectsMesh3Vertices, gDuelEffectsMesh8TexCoords,
          0, 5, 4, 4, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, gDuelEffectsMesh14Vertices, gDuelEffectsMesh14TexCoords,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, gDuelEffectsMesh15Vertices, gDuelEffectsMesh14TexCoords,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, gDuelEffectsMesh16Vertices, gDuelEffectsMesh14TexCoords,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
    },
};
