#include "game/script_assets.h"

extern unsigned char data_020d69c0[];
extern unsigned short data_020d69d8[];
extern unsigned char data_020d69f0[];

struct EffectMeshes data_020d6a00 = {
    {
        { MESH_QUADS, 1, (const u16 *)data_020d69c0, (const short *)data_020d69f0,
          0, 1, 2, 2, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
        { MESH_QUADS, 1, data_020d69d8, (const short *)data_020d69f0,
          0, 1, 2, 2, 0, 0x13000, 0xc100, { 0, 0, 0 }, 0 },
    },
};
