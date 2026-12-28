#include "game/script_assets.h"

#pragma pool_strings on

extern unsigned short data_020cd9c0[];
extern unsigned short data_020cd9d8[];
extern unsigned short data_020cd9f0[];
extern unsigned short data_020cda08[];
extern unsigned short data_020cda20[];
extern unsigned short data_020cdb10[];
extern unsigned short data_020cdb58[];
extern unsigned short data_020cdba0[];
extern unsigned short data_020cdbe8[];
extern unsigned short data_020cdc00[];
extern unsigned short data_020cdc18[];
extern short data_020cdc30[];
extern short data_020cdc40[];
extern short data_020cdc50[];
extern short data_020cdc60[];
extern short data_020cdc70[];
extern short data_020cdca0[];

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

__declspec(align(16)) struct DuelMeshes data_020cdd30 = {
    {
        { MESH_QUADS, 1, data_020cd9c0, data_020cdc30,
          paths.field, 4, 5, 5, 0, 0x30000, 0x2a00, { 0, -32, 0 }, 0 },
        { MESH_QUADS, 1, data_020cd9d8, data_020cdc40,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cd9f0, data_020cdc50,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc60,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cdbe8, data_020cdc40,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cdbe8, data_020cdc50,
          paths.red, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cdc00, data_020cdc40,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cdc18, data_020cdc60,
          paths.blue, 3, 2, 2, 1, 0x0, 0x2e00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc70,
          0, 5, 4, 4, 0, 0x17000, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc70,
          0, 5, 4, 4, 0, 0x16000, 0x1500, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda20, data_020cdc60,
          0, 4, 1, 1, 0, 0x0, 0x2a00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc70,
          0, 5, 4, 4, 0, 0x15000, 0xeb00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc70,
          0, 5, 4, 4, 0, 0x14000, 0xd600, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020cda08, data_020cdc70,
          0, 5, 4, 4, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, data_020cdb10, data_020cdca0,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, data_020cdb58, data_020cdca0,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 3, data_020cdba0, data_020cdca0,
          0, 5, 4, 4, 0, 0x0, 0x0, { 0, 0, 0 }, 0 },
    },
};
