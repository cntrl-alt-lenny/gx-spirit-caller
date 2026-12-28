/* The four quads used by the duel sub-screen models. */
#include "game/script_objects.h"

extern unsigned char data_020e5b30[];
extern unsigned char data_020e5b48[];
extern unsigned char data_020e5b60[];
extern unsigned char data_020e5b80[];
extern unsigned char data_020e5b90[];
extern unsigned char data_020e5ba0[];

ScriptMeshData data_020e5bb0[] = {
    { MESH_QUADS, 1, (const u16 *)data_020e5b30, (const short *)data_020e5b80,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5b48, (const short *)data_020e5b90,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5b48, (const short *)data_020e5ba0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5b60, (const short *)data_020e5b80,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
};
