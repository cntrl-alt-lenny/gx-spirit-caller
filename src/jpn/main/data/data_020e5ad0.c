/* The four quads used by the duel sub-screen models. */
#include "../../game/script_objects.h"

extern unsigned char data_020e5a50[];
extern unsigned char data_020e5a68[];
extern unsigned char data_020e5a80[];
extern unsigned char data_020e5aa0[];
extern unsigned char data_020e5ab0[];
extern unsigned char data_020e5ac0[];

ScriptMeshData data_020e5ad0[] = {
    { MESH_QUADS, 1, (const u16 *)data_020e5a50, (const short *)data_020e5aa0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5a68, (const short *)data_020e5ab0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5a68, (const short *)data_020e5ac0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
    { MESH_QUADS, 1, (const u16 *)data_020e5a80, (const short *)data_020e5aa0,
      0, 4, 3, 3, 1, 0x36000, 0x2c00,
      { 0, 0, 0 }, MESH_KEEP_PALETTE },
};
