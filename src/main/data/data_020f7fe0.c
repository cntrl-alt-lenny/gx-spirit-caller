/* Pack and card quads with separate texture and palette addresses. */
#include "game/script_assets.h"

extern unsigned char data_020f7f70[];
extern unsigned char data_020f7f88[];
extern unsigned char data_020f7fa0[];

/* Packed strings. The descriptors below select the files for each asset. */
struct {
    char pack01[17];
    char card0000[31];
} data_020f7fb0 = {
    "/Pack/pack01.5tx",
    "/card128/0000.5tx",
};

struct PackMeshes data_020f7fe0 = {
    {
        { MESH_QUADS, 1, (const u16 *)data_020f7f70, (const short *)data_020f7fa0,
          data_020f7fb0.pack01, 5, 3, 4, 0, 0x17000, 0x0,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          data_020f7fb0.card0000, 5, 4, 4, 0, 0x15000, 0xb700,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          0, 5, 4, 4, 0, 0x14000, 0xa200,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          0, 5, 4, 4, 0, 0x13000, 0x8d00,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          0, 5, 4, 4, 0, 0x12000, 0x7800,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          0, 5, 4, 4, 0, 0x11000, 0x6300,
          { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, (const u16 *)data_020f7f88, (const short *)data_020f7fa0,
          0, 5, 4, 4, 0, 0x10000, 0x4e00,
          { 0, 0, 0 }, 0 },
    },
};
