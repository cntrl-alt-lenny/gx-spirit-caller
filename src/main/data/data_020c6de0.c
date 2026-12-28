#include "game/script_assets.h"

extern unsigned char data_020c6d80[];
extern unsigned char data_020c6d98[];
extern unsigned char data_020c6db0[];
extern char data_020c6dc0[];

struct StaffRollMeshes data_020c6de0 = {
    {
        { MESH_QUADS, 1, (const u16 *)data_020c6d98, (const short *)data_020c6db0,
          data_020c6dc0, 3, 2, 2, 1, 0x0, 0x2c00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x15000, 0xb700, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x14000, 0xa200, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x13000, 0x8d00, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x12000, 0x7800, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x11000, 0x6300, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020c6d80, (const short *)data_020c6db0,
          0, 5, 4, 4, 0, 0x10000, 0x4e00, { 0, 0, 0 }, 0 },
    },
};
